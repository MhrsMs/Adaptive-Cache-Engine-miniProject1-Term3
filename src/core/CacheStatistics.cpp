#include "core/CacheStatistics.h"
#include <iomanip>
#include <sstream>
std::string CacheStatistics::rate(bool miss) const {
  if (!gets())
    return "N/A";
  std::ostringstream s;
  s << std::fixed << std::setprecision(2)
    << 100.0 * (miss ? misses : hits) / gets() << "%";
  return s.str();
}
