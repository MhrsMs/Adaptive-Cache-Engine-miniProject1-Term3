#pragma once
#include <string>
#include <vector>
class RequestWindow {
  std::vector<std::string> keys;
  size_t start = 0, used = 0;

public:
  explicit RequestWindow(size_t);
  void append(const std::string &);
  bool full() const { return used == keys.size(); }
  size_t size() const { return used; }
  const std::string &at(size_t) const;
};
