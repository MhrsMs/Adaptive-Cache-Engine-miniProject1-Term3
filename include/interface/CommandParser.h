#pragma once
#include "common/Types.h"
#include "workload/Workload.h"
struct Command {
  std::string action, key, value;
  Mode mode = Mode::FIFO;
  Pattern pattern = Pattern::Explicit;
  size_t count = 0, keys = 0;
  double skew = 0;
};
struct CommandParser {
  static Command parse(const std::string &);
};
