#include "cache/FIFOCache.h"
CacheEntry *FIFOCache::victim() const { return order.front(); }
void FIFOCache::touch(CacheEntry *) {}
void FIFOCache::append(std::unique_ptr<CacheEntry> e) {
  order.pushBack(std::move(e));
}
