#pragma once
#include "Workload.h"
#include "cache/CacheManager.h"
struct Result {
  Mode mode;
  size_t requests;
  CacheStatistics stats;
  std::vector<Evaluation> decisions;
  uint64_t phaseHits = 0, probeHits = 0;
  std::vector<uint64_t> hitsAtEvaluation;
};
struct WorkloadRunner {
  static Result run(const Workload &, CacheManager &);
};