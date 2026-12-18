#pragma once
#include <iostream>
#include <stdexcept>
#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      std::cerr << __FILE__ << ":" << __LINE__ << " failed: " << #expr         \
                << "\n";                                                       \
      return 1;                                                                \
    }                                                                          \
  } while (false)
#define INVALID(expr)                                                          \
  do {                                                                         \
    bool caught = false;                                                       \
    try {                                                                      \
      expr;                                                                    \
    } catch (const std::invalid_argument &) {                                  \
      caught = true;                                                           \
    }                                                                          \
    CHECK(caught);                                                             \
  } while (false)