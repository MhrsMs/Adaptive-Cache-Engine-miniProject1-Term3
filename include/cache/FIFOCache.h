#pragma once
#include "CachePolicy.h"
class FIFOCache final : public CachePolicy {
  CacheEntry *victim() const override;
  void touch(CacheEntry *) override;
  void append(std::unique_ptr<CacheEntry>) override;

public:
  using CachePolicy::CachePolicy;
  Mode mode() const override { return Mode::FIFO; }
};
