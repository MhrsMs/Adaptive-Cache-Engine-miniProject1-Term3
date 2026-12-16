#pragma once
#include <cstdint>
#include <string>
struct CacheStatistics {
  uint64_t hits = 0, misses = 0, evictions = 0, switches = 0;
  uint64_t gets() const { return hits + misses; }
  std::string rate(bool miss = false) const;
};