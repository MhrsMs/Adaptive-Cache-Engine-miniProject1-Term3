#pragma once
#include "CachePolicy.h"
struct CacheFactory {
  static std::unique_ptr<CachePolicy> create(Mode, size_t);
};
