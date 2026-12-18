#pragma once
#include "CommandParser.h"
#include "workload/ComparisonEngine.h"
#include <ostream>
class CommandHandler {
  std::unique_ptr<CacheManager> cache;
  uint32_t seed = 1;
  size_t w = 100, e = 25;

public:
  bool execute(const Command &, std::ostream &);
};
