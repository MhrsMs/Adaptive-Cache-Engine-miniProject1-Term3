#pragma once
#include "Workload.h"
struct WorkloadGenerator {
  static Workload generate(Pattern, size_t capacity, size_t count,
                           uint32_t seed, size_t keys = 0, double skew = 0);
};
