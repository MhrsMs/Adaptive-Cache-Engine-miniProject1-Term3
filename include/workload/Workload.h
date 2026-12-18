#pragma once
#include "Request.h"
#include <cstdint>
#include <vector>
enum class Pattern { HotSet, Scan, Changing, Zipf, Explicit };
struct Workload {
  Pattern pattern = Pattern::Explicit;
  uint32_t seed = 1;
  std::vector<Request> requests;
  size_t shift = 0, probe = 0;
};
