#include "interface/CommandHandler.h"
#include "workload/WorkloadGenerator.h"
#include <stdexcept>
static void metrics(std::ostream &out, Mode mode, const CacheStatistics &s) {
  out << name(mode) << " GETs=" << s.gets() << " hits=" << s.hits
      << " misses=" << s.misses << " hitRate=" << s.rate()
      << " missRate=" << s.rate(true) << " evictions=" << s.evictions
      << " switches="
      << (mode == Mode::Adaptive ? std::to_string(s.switches) : "N/A");
}
static void decision(std::ostream &out, const Evaluation &d) {
  out << "GET#" << d.getNumber << " FIFO_hits=" << d.fifoHits
      << " LRU_hits=" << d.lruHits << " " << name(d.before) << " -> "
      << name(d.after) << (d.before == d.after ? " KEEP" : " SWITCH") << '\n';
}
bool CommandHandler::execute(const Command &c, std::ostream &out) {
  const auto &a = c.action;
  if (a == "EXIT")
    return false;
  if (a == "HELP")
    out << "CREATE capacity | PUT key value | GET key | REMOVE key | CLEAR | "
           "DISPLAY | STATS | HISTORY\nMODE FIFO|LRU|ADAPTIVE | CONFIG "
           "WINDOW|INTERVAL n | SEED n | EXIT\nREPLAY or COMPARE followed by "
           "HOTSET|SCAN|CHANGING count or ZIPF N count s";
  else if (a == "CREATE") {
    cache = std::make_unique<CacheManager>(c.count, Mode::FIFO, w, e);
    out << "CREATED capacity=" << c.count;
  } else if (a == "SEED") {
    seed = static_cast<uint32_t>(c.count);
    out << "seed=" << seed;
  } else if (a == "CONFIG") {
    auto nw = c.key == "WINDOW" ? c.count : w,
         ne = c.key == "INTERVAL" ? c.count : e;
    if (cache)
      cache->configure(nw, ne);
    w = nw;
    e = ne;
    out << "W=" << w << " E=" << e;
  } else if (!cache)
    throw std::invalid_argument("use CREATE first");
  else if (a == "MODE") {
    cache->setMode(c.mode);
    out << "mode=" << name(cache->mode())
        << " active=" << name(cache->active());
  } else if (a == "PUT") {
    auto r = cache->put(c.key, c.value);
    out << (r.updated ? "UPDATED" : "INSERTED");
    if (!r.evicted.empty())
      out << " EVICTED " << r.evicted;
  } else if (a == "GET") {
    auto previous = cache->active();
    auto v = cache->get(c.key);
    out << (v ? "HIT: " + *v : "MISS");
    if (previous != cache->active())
      out << " SWITCH -> " << name(cache->active());
  } else if (a == "REMOVE")
    out << (cache->remove(c.key) ? "REMOVED" : "NOT PRESENT");
  else if (a == "CLEAR") {
    cache->clear();
    out << "CLEARED";
  } else if (a == "DISPLAY") {
    out << (cache->active() == Mode::FIFO ? "FIFO oldest -> newest"
                                          : "LRU least -> most recent");
    for (const auto &entry : cache->entries())
      out << " " << entry.first << "=" << entry.second;
    out << " size=" << cache->size() << "/" << cache->capacity();
  } else if (a == "STATS") {
    metrics(out, cache->mode(), cache->stats());
    out << " active=" << name(cache->active()) << " size=" << cache->size()
        << " capacity=" << cache->capacity() << " W=" << w << " E=" << e
        << " evaluations=" << cache->history().size();
  } else if (a == "HISTORY") {
    for (auto &d : cache->history())
      decision(out, d);
    out << "evaluations=" << cache->history().size();
  } else {
    auto workload = WorkloadGenerator::generate(c.pattern, cache->capacity(),
                                                c.count, seed, c.keys, c.skew);
    std::vector<Result> rows;
    if (a == "COMPARE")
      rows = ComparisonEngine::compare(workload, cache->capacity(), w, e);
    else
      rows.push_back(WorkloadRunner::run(workload, *cache));
    out << "seed=" << seed << " capacity=" << cache->capacity() << " W=" << w
        << " E=" << e;
    if (c.pattern == Pattern::Zipf)
      out << " N=" << c.keys << " s=" << c.skew;
    for (auto &row : rows) {
      out << "\n";
      metrics(out, row.mode, row.stats);
      out << " requests=" << row.requests
          << " evaluations=" << row.decisions.size();
      if (workload.probe)
        out << " probeHits=" << row.probeHits << "/"
            << (row.requests - workload.probe);
      else if (workload.shift)
        out << " phase2Hits=" << row.phaseHits << "/"
            << (row.requests - workload.shift);
    }
  }
  out << '\n';
  return true;
}
