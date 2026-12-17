#pragma once
#include "ShadowCache.h"
struct Evaluation {
  uint64_t getNumber, fifoHits, lruHits;
  Mode before, after;
};
class AdaptiveController {
  RequestWindow window;
  ShadowCache fifo, lru;
  size_t interval, remaining;
  std::vector<Evaluation> log;

public:
  AdaptiveController(size_t capacity, size_t w, size_t e);
  Mode record(const std::string &, Mode, uint64_t);
  const auto &history() const { return log; }
};