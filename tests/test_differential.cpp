#include "cache/CacheManager.h"
#include "check.h"
#include <algorithm>
#include <random>
// A small linear oracle exercises the real index and list against a different
// representation.
int main() {
  std::mt19937 rng(37);
  for (size_t capacity : {1, 3, 17, 100}) {
    CacheManager c(capacity);
    Entries model;
    for (int i = 0; i < 10000; ++i) {
      auto k = std::to_string(rng() % 150), v = std::to_string(i);
      auto it = std::find_if(model.begin(), model.end(),
                             [&](const auto &pair) { return pair.first == k; });
      bool found = it != model.end();
      switch (rng() % 5) {
      case 0:
        c.setMode(rng() % 2 ? Mode::FIFO : Mode::LRU);
        break;
      case 1:
        CHECK(c.remove(k) == found);
        if (found)
          model.erase(it);
        break;
      case 2: {
        auto actual = c.get(k);
        CHECK(bool(actual) == found);
        if (found) {
          CHECK(actual == it->second);
          if (c.active() == Mode::LRU)
            std::rotate(it, it + 1, model.end());
        }
        break;
      }
      default: {
        auto r = c.put(k, v);
        CHECK(r.updated == found);
        if (found) {
          it->second = v;
          if (c.active() == Mode::LRU)
            std::rotate(it, it + 1, model.end());
        } else {
          if (model.size() == capacity) {
            CHECK(r.evicted == model.front().first);
            model.erase(model.begin());
          }
          model.emplace_back(k, v);
        }
      }
      }
      CHECK(c.entries() == model);
    }
  }
}
