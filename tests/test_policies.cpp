#include "cache/CacheFactory.h"
#include "check.h"
int main() {
  INVALID(CacheFactory::create(Mode::FIFO, 0));
  for (auto m : {Mode::FIFO, Mode::LRU}) {
    auto c = CacheFactory::create(m, 3);
    for (auto k : {"A", "B", "C"})
      c->put(k, k);
    CHECK(c->get("A") == "A");
    auto before = c->entries();
    CHECK(!c->get("X") && before == c->entries());
    CHECK(c->put("D", "4").evicted == (m == Mode::FIFO ? "A" : "B"));
    CHECK(!c->remove("X") && c->remove("D") && c->stats.evictions == 1);
    c->clear();
    for (auto k : {"A", "B", "C"})
      c->put(k, k);
    CHECK(c->put("A", "new").updated && c->size() == 3);
    CHECK(c->put("D", "4").evicted == (m == Mode::FIFO ? "A" : "B"));
    c->clear();
    CHECK(!c->stats.gets() && !c->size());
    c = CacheFactory::create(m, 1);
    c->put("X", "Y");
    c->put("X", "Z");
    CHECK(c->get("X") == "Z" && c->put("A", "1").evicted == "X");
  }
}
