#include "core/CacheEntry.h"
#include <utility>
CacheEntry::CacheEntry(std::string k, std::string v)
    : key(std::move(k)), value(std::move(v)) {}
