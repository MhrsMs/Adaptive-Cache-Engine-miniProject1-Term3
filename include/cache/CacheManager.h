#pragma once
#include "adaptive/AdaptiveController.h"
class CacheManager {
  std::unique_ptr<CachePolicy> mainCache;
  std::unique_ptr<AdaptiveController> controller;
  size_t w, e;
  void migrate(Mode);

public:
  explicit CacheManager(size_t, Mode = Mode::FIFO, size_t window = 100,
                        size_t interval = 25);
  void setMode(Mode);
  void clear();
  Mode mode() const { return controller ? Mode::Adaptive : active(); }
  Mode active() const { return mainCache->mode(); }
  size_t capacity() const { return mainCache->capacity(); }
  size_t size() const { return mainCache->size(); }
  Entries entries() const { return mainCache->entries(); }
  const CacheStatistics &stats() const { return mainCache->stats; }
  const std::vector<Evaluation> &history() const;
  PutResult put(const std::string &k, const std::string &v) {
    return mainCache->put(k, v);
  }
  bool remove(const std::string &k) { return mainCache->remove(k); }
  std::optional<std::string> get(const std::string &, bool admit = false);
  void configure(size_t, size_t);
};
