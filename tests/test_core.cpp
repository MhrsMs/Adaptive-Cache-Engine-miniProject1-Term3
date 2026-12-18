#include "check.h"
#include "core/CacheStatistics.h"
#include "core/DoublyLinkedList.h"
#include "core/HashTable.h"
int main() {
  DoublyLinkedList l;
  HashTable h;
  CacheStatistics s;
  CHECK(!l.front() && !l.back() && s.rate() == "N/A");
  s.hits = 3;
  s.misses = 1;
  CHECK(s.rate() == "75.00%" && s.rate(true) == "25.00%");
  for (int i = 0; i < 10000; i++) {
    auto e = std::make_unique<CacheEntry>(std::to_string(i), "v");
    h.insert(e.get());
    l.pushBack(std::move(e));
  }
  CHECK(h.bucketCount() > 8 && h.size() == l.size());
  for (int i = 0; i < 10000; i++)
    CHECK(h.find(std::to_string(i))->key == std::to_string(i));
  auto p = h.find("42");
  l.moveToFront(p);
  CHECK(l.front() == p);
  for (auto k : {"42", "9999", "50"}) {
    auto e = h.find(k);
    CHECK(h.erase(k));
    l.remove(e);
    CHECK(!h.find(k) && !h.erase(k));
  }
  CHECK(l.front()->key == "0" && l.back()->key == "9998");
  h.clear();
  l.clear();
  l.pushFront(std::make_unique<CacheEntry>("X"));
  CHECK(l.front() == l.back());
  l.remove(l.back());
  CHECK(!l.size());
  CacheEntry a("k"), b("k");
  h.insert(&a);
  h.insert(&b);
  CHECK(h.find("k") == &b && h.size() == 1);
}
