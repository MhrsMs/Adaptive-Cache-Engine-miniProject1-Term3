#pragma once
#include "WorkloadRunner.h"
struct ComparisonEngine {
  static std::vector<Result> compare(const Workload &, size_t, size_t = 100,
                                     size_t = 25);
};
