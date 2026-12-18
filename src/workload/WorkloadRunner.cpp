#include "workload/WorkloadRunner.h"
#include <stdexcept>
Result WorkloadRunner::run(const Workload &w, CacheManager &cache) {
  if (w.requests.empty())
    throw std::invalid_argument("empty workload");
  auto base = cache.stats();
  Result r{cache.mode(), w.requests.size(), {}, {}, 0, 0, {}};
  for (size_t i = 0; i < w.requests.size(); ++i) {
    const auto &q = w.requests[i];
    if (q.op == Op::Put)
      cache.put(q.key, q.value);
    else if (q.op == Op::Remove)
      cache.remove(q.key);
    else {
      auto n = cache.history().size();
      bool hit = cache.get(q.key, w.pattern != Pattern::Explicit).has_value();
      if (hit && w.shift && i >= w.shift)
        ++r.phaseHits;
      if (hit && w.probe && i >= w.probe)
        ++r.probeHits;
      if (cache.history().size() > n) {
        r.decisions.push_back(cache.history().back());
        r.hitsAtEvaluation.push_back(cache.stats().hits - base.hits);
      }
    }
  }
  auto end = cache.stats();
  r.stats = {end.hits - base.hits, end.misses - base.misses,
             end.evictions - base.evictions, end.switches - base.switches};
  return r;
}