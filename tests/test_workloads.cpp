#include "check.h"
#include "workload/ComparisonEngine.h"
#include "workload/WorkloadGenerator.h"
int main() {
  for (auto p :
       {Pattern::HotSet, Pattern::Changing, Pattern::Scan, Pattern::Zipf}) {
    auto a = WorkloadGenerator::generate(p, 8, 2000, 42, 100, 1.2);
    auto b = WorkloadGenerator::generate(p, 8, 2000, 42, 100, 1.2);
    for (size_t i = 0; i < 2000; ++i)
      CHECK(a.requests[i].key == b.requests[i].key);
    auto x = ComparisonEngine::compare(a, 8);
    auto y = ComparisonEngine::compare(b, 8);
    CHECK(x.size() == 3 && x[2].decisions.size() == 77);
    for (size_t i = 0; i < 3; i++) {
      CHECK(x[i].stats.gets() == 2000 && x[i].stats.hits == y[i].stats.hits);
      if (p == Pattern::Scan)
        CHECK(!x[i].probeHits && x[i].stats.evictions == 1992);
    }
    if (p == Pattern::Changing)
      CHECK(a.shift == 1000 && a.requests[999].key[0] == 'A' &&
            a.requests[1000].key[0] == 'B');
  }
  Workload explicitTrace;
  explicitTrace.requests = {{Op::Get, "x", {}},
                            {Op::Get, "x", {}},
                            {Op::Put, "x", "42"},
                            {Op::Get, "x", {}},
                            {Op::Remove, "x", {}}};
  CacheManager c(2);
  auto r = WorkloadRunner::run(explicitTrace, c);
  CHECK(r.stats.hits == 1 && r.stats.misses == 2 && !c.size());
  INVALID(WorkloadGenerator::generate(Pattern::Scan, 3, 5, 0));
}
