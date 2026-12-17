#include "workload/ComparisonEngine.h"
std::vector<Result> ComparisonEngine::compare(const Workload &trace,
                                              size_t capacity, size_t w,
                                              size_t e) {
  std::vector<Result> results;
  for (auto m : {Mode::FIFO, Mode::LRU, Mode::Adaptive}) {
    CacheManager independent(capacity, m, w, e);
    results.push_back(WorkloadRunner::run(trace, independent));
  }
  return results;
}
