#include "workload/WorkloadGenerator.h"
#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>
Workload WorkloadGenerator::generate(Pattern p, size_t c, size_t count,
                                     uint32_t seed, size_t keys, double skew) {
  if (!count || !c || count > 1000000 || c > 1000000 || p == Pattern::Explicit)
    throw std::invalid_argument("invalid workload size or pattern");
  Workload w;
  w.pattern = p;
  w.seed = seed;
  w.requests.reserve(count);
  std::mt19937 rng(seed);
  auto get = [&](std::string k) {
    w.requests.push_back({Op::Get, std::move(k), {}});
  };
  if (p == Pattern::Zipf) {
    if (!keys || keys > 1000000 || !std::isfinite(skew) || skew < 0)
      throw std::invalid_argument("Zipf requires positive N and finite s >= 0");
    std::vector<double> weights(keys);
    for (size_t i = 0; i < keys; ++i)
      weights[i] = std::pow(double(i + 1), -skew);
    std::discrete_distribution<size_t> rank(weights.begin(), weights.end());
    for (size_t i = 0; i < count; ++i)
      get(std::to_string(rank(rng) + 1));
  } else if (p == Pattern::Scan) {
    if (count <= 3 * c)
      throw std::invalid_argument(
          "SCAN needs more than 3 * capacity GETs for warm-up, scan and probe");
    for (size_t i = 0; i < c; i++)
      get("H" + std::to_string(i));
    w.shift = c;
    w.probe = count - c;
    for (size_t i = c; i < w.probe; i++)
      get("S" + std::to_string(i));
    for (size_t i = 0; i < c; i++)
      get("H" + std::to_string(i));
  } else {
    if (p == Pattern::Changing) {
      if (count < 2)
        throw std::invalid_argument("CHANGING needs two phases");
      w.shift = count / 2;
    }
    std::bernoulli_distribution popular(0.8);
    std::uniform_int_distribution<size_t> hot(0,
                                              std::max<size_t>(1, c / 2) - 1),
        cold(c, 4 * c);
    for (size_t i = 0; i < count; i++)
      get((w.shift && i >= w.shift ? "B" : "A") +
          std::to_string(popular(rng) ? hot(rng) : cold(rng)));
  }
  return w;
}