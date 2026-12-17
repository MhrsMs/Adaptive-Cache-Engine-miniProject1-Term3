#include "adaptive/RequestWindow.h"
#include <stdexcept>
RequestWindow::RequestWindow(size_t w) : keys(w) {
  if (!w)
    throw std::invalid_argument("window must be positive");
}
void RequestWindow::append(const std::string &k) {
  keys[(start + used) % keys.size()] = k;
  if (full())
    start = (start + 1) % keys.size();
  else
    ++used;
}
const std::string &RequestWindow::at(size_t i) const {
  if (i >= used)
    throw std::out_of_range("window index");
  return keys[(start + i) % keys.size()];
}
