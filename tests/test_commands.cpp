#include "check.h"
#include "interface/ConsoleUI.h"
#include <sstream>
int main() {
  for (auto s : {"CREATE 0", "CREATE -1", "CREATE 2 a", "PUT x",
                 "SEED 4294967296", "CONFIG WINDOW 0", "MODE bad",
                 "COMPARE ZIPF 3 2 nan", "COMPARE ZIPF 3 1 -2", "EXIT x"}) {
    INVALID(CommandParser::parse(s));
  }
  std::istringstream in(R"(GET x
CREATE 3
PUT A x
PUT A y
GET A
MODE LRU
MODE ADAPTIVE
CONFIG WINDOW 6
CONFIG INTERVAL 2
SEED 42
COMPARE ZIPF 100 2000 1.2
DISPLAY
STATS
REMOVE A
GET A
REPLAY HOTSET 20
HISTORY
CLEAR
CLEAR
CREATE 1
EXIT
PUT x afterexit)");
  std::ostringstream out;
  CommandHandler handler;
  ConsoleUI::run(in, out, handler);
  for (auto s : {"use CREATE first", "UPDATED", "HIT: y", "ADAPTIVE GETs=2000",
                 "A=y", "ADAPTIVE GETs=1 hits=1", "REMOVED", "MISS", "GET#",
                 "CLEARED", "CREATED capacity=1"})
    CHECK(out.str().find(s) != std::string::npos);
  CHECK(out.str().find("afterexit") == std::string::npos);
}
