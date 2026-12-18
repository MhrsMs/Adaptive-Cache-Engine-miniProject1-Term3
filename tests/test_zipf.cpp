#include "check.h"
#include "workload/WorkloadGenerator.h"
#include <cmath>
#include <limits>
int main() {
  for (double s : {0., 1., 2.}) {
    auto w = WorkloadGenerator::generate(Pattern::Zipf, 4, 100000, 7, 10, s);
    int counts[11] = {};
    double sum = 0;
    for (auto &q : w.requests) {
      auto k = std::stoi(q.key);
      CHECK(k >= 1 && k <= 10);
      counts[k]++;
    }
    for (int i = 1; i <= 10; i++)
      sum += std::pow(i, -s);
    for (int i = 1; i <= 10; i++)
      CHECK(std::abs(counts[i] / 100000. - std::pow(i, -s) / sum) < 0.006);
  }
  INVALID(WorkloadGenerator::generate(Pattern::Zipf, 1, 10, 1, 0, 0));
  INVALID(WorkloadGenerator::generate(Pattern::Zipf, 1, 10, 1, 5, -1));
  INVALID(WorkloadGenerator::generate(Pattern::Zipf, 1, 10, 1, 5,
                                      std::numeric_limits<double>::infinity()));
}
