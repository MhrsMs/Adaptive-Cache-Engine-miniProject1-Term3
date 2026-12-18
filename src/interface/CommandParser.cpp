#include "interface/CommandParser.h"
#include <cctype>
#include <charconv>
#include <cmath>
#include <sstream>
#include <stdexcept>
static std::string upper(std::string s) {
  for (auto &x : s)
    x = char(std::toupper(static_cast<unsigned char>(x)));
  return s;
}
static uint32_t number(const std::string &s, bool seed = false) {
  uint32_t v = 0;
  auto end = s.data() + s.size();
  auto r = std::from_chars(s.data(), end, v);
  if (r.ec != std::errc{} || r.ptr != end || (!seed && (!v || v > 1000000)))
    throw std::invalid_argument(seed ? "seed must be 0..4294967295"
                                     : "expected integer 1..1000000");
  return v;
}
Command CommandParser::parse(const std::string &line) {
  std::istringstream input(line);
  auto token = [&]() {
    std::string t;
    if (!(input >> t))
      throw std::invalid_argument("missing argument");
    return t;
  };
  Command c;
  auto a = c.action = upper(token());
  if (a == "CREATE" || a == "SEED")
    c.count = number(token(), a == "SEED");
  else if (a == "GET" || a == "REMOVE" || a == "PUT") {
    c.key = token();
    if (a == "PUT")
      c.value = token();
  } else if (a == "MODE") {
    auto m = upper(token());
    if (m == "LRU")
      c.mode = Mode::LRU;
    else if (m == "ADAPTIVE")
      c.mode = Mode::Adaptive;
    else if (m != "FIFO")
      throw std::invalid_argument("unknown mode");
  } else if (a == "CONFIG") {
    c.key = upper(token());
    if (c.key != "WINDOW" && c.key != "INTERVAL")
      throw std::invalid_argument("expected WINDOW or INTERVAL");
    c.count = number(token());
  } else if (a == "COMPARE" || a == "REPLAY") {
    auto p = upper(token());
    if (p == "HOTSET")
      c.pattern = Pattern::HotSet;
    else if (p == "SCAN")
      c.pattern = Pattern::Scan;
    else if (p == "CHANGING")
      c.pattern = Pattern::Changing;
    else if (p == "ZIPF") {
      c.pattern = Pattern::Zipf;
      c.keys = number(token());
    } else
      throw std::invalid_argument("unknown workload");
    c.count = number(token());
    if (c.pattern == Pattern::Zipf) {
      auto s = token();
      size_t used = 0;
      c.skew = std::stod(s, &used);
      if (used != s.size() || !std::isfinite(c.skew) || c.skew < 0)
        throw std::invalid_argument("invalid skew");
    }
  } else if (a != "DISPLAY" && a != "STATS" && a != "CLEAR" && a != "EXIT" &&
             a != "HELP" && a != "HISTORY")
    throw std::invalid_argument("unknown command");
  std::string extra;
  if (input >> extra)
    throw std::invalid_argument("extra argument");
  return c;
}
