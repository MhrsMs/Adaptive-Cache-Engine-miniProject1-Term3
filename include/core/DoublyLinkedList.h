#pragma once
#include "CacheEntry.h"
#include <memory>
#include <utility>
#include <vector>
using Entries = std::vector<std::pair<std::string, std::string>>;
class DoublyLinkedList {
  CacheEntry head, tail;
  size_t count = 0;
  void linkBefore(CacheEntry *, CacheEntry *);
  void unlink(CacheEntry *);

public:
  DoublyLinkedList();
  ~DoublyLinkedList();
  void pushFront(std::unique_ptr<CacheEntry>);
  void pushBack(std::unique_ptr<CacheEntry>);
  void moveToFront(CacheEntry *);
  void remove(CacheEntry *);
  void clear();
  size_t size() const { return count; }
  CacheEntry *front() const { return count ? head.next : nullptr; }
  CacheEntry *back() const { return count ? tail.prev : nullptr; }
  Entries entries(bool reverse = false) const;
};