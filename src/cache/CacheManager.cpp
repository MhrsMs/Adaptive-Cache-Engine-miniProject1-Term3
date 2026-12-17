#include "cache/CacheManager.h"
#include <stdexcept>
CacheManager::CacheManager(size_t c, Mode m, size_t window, size_t interval)
    : mainCache(CacheFactory::create(Mode::FIFO, c)), w(window), e(interval) {
  configure(w, e);
  setMode(m);
}
void CacheManager::configure(size_t window, size_t interval) {
  if (!window || !interval)
    throw std::invalid_argument("W and E must be positive");
  if (controller)
    controller =
        std::make_unique<AdaptiveController>(capacity(), window, interval);
  w = window;
  e = interval;
}
void CacheManager::migrate(Mode m) {
  if (active() == m)
    return;
  auto replacement = CacheFactory::create(m, capacity());
  for (const auto &item : entries())
    replacement->put(item.first, item.second);
  replacement->stats = stats();
  mainCache.swap(replacement);
}
void CacheManager::setMode(Mode m) {
  if (mode() == m)
    return;
  if (m == Mode::Adaptive)
    controller = std::make_unique<AdaptiveController>(capacity(), w, e);
  else {
    migrate(m);
    controller.reset();
  }
}
void CacheManager::clear() { *this = CacheManager(capacity(), mode(), w, e); }
const std::vector<Evaluation> &CacheManager::history() const {
  static const std::vector<Evaluation> empty;
  return controller ? controller->history() : empty;
}
std::optional<std::string> CacheManager::get(const std::string &key,
                                             bool admit) {
  auto result = mainCache->get(key);
  if (admit && !result)
    put(key, key);
  if (controller) {
    auto winner = controller->record(key, active(), stats().gets());
    if (winner != active()) {
      migrate(winner);
      ++mainCache->stats.switches;
    }
  }
  return result;
}
