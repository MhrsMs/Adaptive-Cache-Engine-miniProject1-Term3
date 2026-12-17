#include "adaptive/ShadowCache.h"
CacheStatistics ShadowCache::simulate(const RequestWindow &w) {
  cache->clear();
  for (size_t i = 0; i < w.size(); ++i) {
    const auto &k = w.at(i);
    if (!cache->get(k))
      cache->put(k, k);
  }
  return cache->stats;
}
