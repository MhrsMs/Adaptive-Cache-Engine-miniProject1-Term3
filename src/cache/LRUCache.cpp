#include "cache/LRUCache.h"
CacheEntry *LRUCache::victim() const { return order.back(); }
void LRUCache::touch(CacheEntry *e) { order.moveToFront(e); }
void LRUCache::append(std::unique_ptr<CacheEntry> e) {
  order.pushFront(std::move(e));
}
