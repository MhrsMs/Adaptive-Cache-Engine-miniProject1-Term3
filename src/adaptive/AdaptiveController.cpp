#include "adaptive/AdaptiveController.h"
#include <stdexcept>
AdaptiveController::AdaptiveController(size_t c, size_t w, size_t e)
    : window(w), fifo(Mode::FIFO, c), lru(Mode::LRU, c), interval(e),
      remaining(w) {
  if (!e)
    throw std::invalid_argument("interval must be positive");
}
Mode AdaptiveController::record(const std::string &k, Mode active,
                                uint64_t number) {
  window.append(k);
  if (--remaining)
    return active;
  remaining = interval;
  auto f = fifo.simulate(window).hits, l = lru.simulate(window).hits;
  auto winner = f == l ? active : f > l ? Mode::FIFO : Mode::LRU;
  log.push_back({number, f, l, active, winner});
  return winner;
}