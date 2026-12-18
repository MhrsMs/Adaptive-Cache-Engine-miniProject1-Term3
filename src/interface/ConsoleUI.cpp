#include "interface/ConsoleUI.h"
void ConsoleUI::run(std::istream &in, std::ostream &out,
                    CommandHandler &handler) {
  out << "Adaptive Cache Engine | HELP for commands\n";
  std::string line;
  while (out << "cache> " && std::getline(in, line)) {
    if (line.find_first_not_of(" \t\r") == std::string::npos)
      continue;
    try {
      if (!handler.execute(CommandParser::parse(line), out))
        break;
    } catch (const std::exception &e) {
      out << "ERROR: " << e.what() << '\n';
    }
  }
}
