#include "check.h"
#include "workload/ComparisonEngine.h"
#include "workload/WorkloadGenerator.h"
#include <cstdlib>
#include <new>
// Count ordinary scalar allocations in this single-threaded test executable.
static long outstanding = 0;
void *operator new(std::size_t n) {
  if (auto p = std::malloc(n ? n : 1)) {
    ++outstanding;
    return p;
  }
  throw std::bad_alloc();
}
void operator delete(void *p) noexcept {
  if (p) {
    --outstanding;
    std::free(p);
  }
}
void operator delete(void *p, std::size_t) noexcept { ::operator delete(p); }
int main() {
  auto base = outstanding;
  for (unsigned i = 0; i < 10; i++) {
    auto w = WorkloadGenerator::generate(Pattern::Zipf, 12, 1000, i, 500, 1.3);
    auto runs = ComparisonEngine::compare(w, 12, 50, 10);
    CacheManager c(40);
    for (int j = 0; j < 90; j++)
      c.put(std::to_string(j), std::string(500, 'a'));
    c.setMode(Mode::LRU);
    c.remove("76");
    c.clear();
  }
  CHECK(outstanding == base);
}
