#pragma once
#include "common/Types.h"
#include "core/CacheStatistics.h"
#include "core/DoublyLinkedList.h"
#include "core/HashTable.h"
#include <optional>
struct PutResult {
  bool updated = false;
  std::string evicted;
};
class CachePolicy {
  size_t limit;
  HashTable index;
  virtual CacheEntry *victim() const = 0;
  virtual void touch(CacheEntry *) = 0;
  virtual void append(std::unique_ptr<CacheEntry>) = 0;

protected:
  DoublyLinkedList order;

public:
  explicit CachePolicy(size_t);
  virtual ~CachePolicy() = default;
  virtual Mode mode() const = 0;
  CacheStatistics stats;
  size_t capacity() const { return limit; }
  size_t size() const { return order.size(); }
  Entries entries() const { return order.entries(mode() == Mode::LRU); }
  PutResult put(const std::string &, const std::string &);
  std::optional<std::string> get(const std::string &);
  bool remove(const std::string &);
  void clear();
};
