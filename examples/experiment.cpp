#include "workload/ComparisonEngine.h"
#include "workload/WorkloadGenerator.h"
#include <algorithm>
#include <iostream>
int main() {
  auto trace = WorkloadGenerator::generate(Pattern::Changing, 8, 2000, 42);
  for (size_t w : {50, 100, 200})
    for (size_t e : {10, 25, 50}) {
      CacheManager cache(8, Mode::Adaptive, w, e);
      auto r = WorkloadRunner::run(trace, cache);
      std::cout << "W=" << w << " E=" << e << " hits=" << r.stats.hits
                << " rate=" << r.stats.rate()
                << " switches=" << r.stats.switches
                << " evaluations=" << r.decisions.size()
                << " phase2=" << r.phaseHits << "/1000\n";
      if (w != 100 || e != 25)
        continue;
      std::cout << "GET FIFO_hits LRU_hits old new prior25_hits next25_hits\n";
      std::vector<unsigned> prefix{0};
      CacheManager sample(8, Mode::Adaptive, w, e);
      for (const auto &q : trace.requests)
        prefix.push_back(prefix.back() + sample.get(q.key, true).has_value());
      for (const auto &d : r.decisions) {
        auto prior = prefix[d.getNumber] - prefix[d.getNumber - 25];
        auto next =
            prefix[std::min<size_t>(d.getNumber + 25, trace.requests.size())] -
            prefix[d.getNumber];
        std::cout << d.getNumber << " " << d.fifoHits << " " << d.lruHits << " "
                  << name(d.before) << " " << name(d.after) << " " << prior
                  << " " << (d.getNumber == 2000 ? "N/A" : std::to_string(next))
                  << "\n";
      }
    }
}
