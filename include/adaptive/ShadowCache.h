#pragma once
#include "RequestWindow.h"
#include "cache/CacheFactory.h"
class ShadowCache {
  std::unique_ptr<CachePolicy> cache;

public:
  ShadowCache(Mode m, size_t capacity)
      : cache(CacheFactory::create(m, capacity)) {}
  CacheStatistics simulate(const RequestWindow &);
};
