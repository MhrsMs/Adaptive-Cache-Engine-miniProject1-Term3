#pragma once
#include <string>
class DoublyLinkedList;
class CacheEntry {
  friend class DoublyLinkedList;
  CacheEntry *prev = nullptr, *next = nullptr;

public:
  const std::string key;
  std::string value;
  CacheEntry(std::string k = {}, std::string v = {});
  CacheEntry(const CacheEntry &) = delete;
};
