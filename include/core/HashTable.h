#pragma once
#include "CacheEntry.h"
#include <vector>
class HashTable {
  struct Link {
    CacheEntry *entry;
    Link *next;
  };
  std::vector<Link *> buckets;
  size_t count = 0;
  void rehash();

public:
  HashTable() : buckets(8, nullptr) {}
  HashTable(const HashTable &) = delete;
  HashTable &operator=(const HashTable &) = delete;
  ~HashTable() { clear(); }
  CacheEntry *find(const std::string &) const;
  void insert(CacheEntry *);
  bool erase(const std::string &);
  void clear();
  size_t size() const { return count; }
  size_t bucketCount() const { return buckets.size(); }
};
