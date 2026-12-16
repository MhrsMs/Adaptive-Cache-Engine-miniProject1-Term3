#include "core/HashTable.h"
#include <functional>
static size_t slot(const std::string &k, size_t n) {
  return std::hash<std::string>{}(k) % n;
}
CacheEntry *HashTable::find(const std::string &k) const {
  for (auto p = buckets[slot(k, buckets.size())]; p; p = p->next)
    if (p->entry->key == k)
      return p->entry;
  return nullptr;
}
void HashTable::rehash() {
  std::vector<Link *> larger(buckets.size() * 2, nullptr);
  
  for (auto p : buckets)
    while (p) {
      auto next = p->next;
      auto &first = larger[slot(p->entry->key, larger.size())];
      p->next = first;
      first = p;
      p = next;
    }
  buckets.swap(larger);
}
void HashTable::insert(CacheEntry *e) {
  for (auto p = buckets[slot(e->key, buckets.size())]; p; p = p->next)
    if (p->entry->key == e->key) {
      p->entry = e;
      return;
    }
  if ((count + 1) * 4 > buckets.size() * 3)
    rehash();
  auto &first = buckets[slot(e->key, buckets.size())];
  first = new Link{e, first};
  ++count;
}
bool HashTable::erase(const std::string &k) {
  auto p = &buckets[slot(k, buckets.size())];
  while (*p) {
    if ((*p)->entry->key == k) {
      auto old = *p;
      *p = old->next;
      delete old;
      --count;
      return true;
    }
    p = &(*p)->next;
  }
  return false;
}
void HashTable::clear() {
  for (auto &p : buckets)
    while (p) {
      auto old = p;
      p = p->next;
      delete old;
    }
  count = 0;
}
