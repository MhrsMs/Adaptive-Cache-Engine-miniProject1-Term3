#include "cache/CacheFactory.h"
#include "cache/FIFOCache.h"
#include "cache/LRUCache.h"
#include <stdexcept>
std::unique_ptr<CachePolicy> CacheFactory::create(Mode m, size_t c) {
  if (m == Mode::FIFO)
    return std::make_unique<FIFOCache>(c);
  if (m == Mode::LRU)
    return std::make_unique<LRUCache>(c);
  throw std::invalid_argument("adaptive needs a manager");
}