#include "cache/CachePolicy.h"
#include <stdexcept>
CachePolicy::CachePolicy(size_t c) : limit(c) {
  if (!c)
    throw std::invalid_argument("capacity must be positive");
}
PutResult CachePolicy::put(const std::string &k, const std::string &v) {
  if (k.empty())
    throw std::invalid_argument("empty key");
  if (auto p = index.find(k)) {
    p->value = v;
    touch(p);
    return {true, {}};
  }
  PutResult r;
  if (size() == limit)
    r.evicted = victim()->key;
  auto e = std::make_unique<CacheEntry>(k, v);
  
  index.insert(e.get());
  if (!r.evicted.empty()) {
    remove(r.evicted);
    ++stats.evictions;
  }
  append(std::move(e));
  return r;
}
std::optional<std::string> CachePolicy::get(const std::string &k) {
  if (k.empty())
    throw std::invalid_argument("empty key");
  if (auto p = index.find(k)) {
    touch(p);
    ++stats.hits;
    return p->value;
  }
  ++stats.misses;
  return {};
}
bool CachePolicy::remove(const std::string &k) {
  if (k.empty())
    throw std::invalid_argument("empty key");
  auto p = index.find(k);
  if (!p)
    return false;
  index.erase(k);
  order.remove(p);
  return true;
}
void CachePolicy::clear() {
  index.clear();
  order.clear();
  stats = {};
}
