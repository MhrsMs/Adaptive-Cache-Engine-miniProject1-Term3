#pragma once
#include "CommandHandler.h"
#include <istream>
struct ConsoleUI {
  static void run(std::istream &, std::ostream &, CommandHandler &);
};
