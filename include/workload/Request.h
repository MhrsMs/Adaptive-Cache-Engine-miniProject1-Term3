#pragma once
#include <string>
enum class Op { Get, Put, Remove };
struct Request {
  Op op;
  std::string key, value;
};
