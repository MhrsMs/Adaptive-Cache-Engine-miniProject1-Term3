#include "cache/CacheManager.h"
#include "check.h"
int main() {
  RequestWindow w(3);
  for (auto k : {"A", "B", "C", "D"})
    w.append(k);
  CHECK(w.full() && w.at(0) == "B" && w.at(2) == "D");
  INVALID(CacheManager(3, Mode::Adaptive, 0, 1));
  INVALID(CacheManager(3, Mode::Adaptive, 1, 0));
  CacheManager c(3, Mode::Adaptive, 6, 6);
  c.put("X", "secret");
  c.remove("Y");
  for (char k : std::string("ABCAD"))
    c.get(std::string(1, k));
  CHECK(c.history().empty());
  c.get("A");
  CHECK(c.active() == Mode::LRU && c.stats().switches == 1 &&
        c.stats().hits == 0 && c.stats().misses == 6);
  CHECK(c.entries().at(0).second == "secret" && c.size() == 1 &&
        !c.stats().evictions);
  for (char k : std::string("ZZZZZZABCADB"))
    c.get(std::string(1, k));
  CHECK(c.history().size() == 3 && c.history()[1].after == Mode::LRU &&
        c.active() == Mode::FIFO && c.stats().switches == 2);
  c.clear();
  CHECK(!c.stats().gets() && c.history().empty());
  CacheManager d(3, Mode::Adaptive);
  for (int i = 1; i <= 150; i++) {
    d.put("a", "b");
    d.get("a");
    CHECK(d.history().size() == (i < 100 ? 0u : 1u + (i - 100) / 25));
  }
  CHECK(d.stats().hits == 150 && d.history()[1].fifoHits == 99 &&
        !d.stats().switches);
  d.setMode(Mode::LRU);
  CHECK(d.get("a") == "b" && d.stats().hits == 151);
}
