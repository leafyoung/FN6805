// https://github.com/leafyoung/FN6805/tree/main/55-span
// C++20: set the project's C++ standard to C++20
#include <iostream>
#include <numeric>
#include <span>
#include <vector>
double mean(std::span<const double> xs) { // xs must not be empty
  const double sum = std::accumulate(xs.begin(), xs.end(), 0.0);
  return sum / static_cast<double>(xs.size());
}
int main() {
  const std::vector<double> px{100, 102, 101, 105, 107};
  const std::span<const double> all{px};
  for (std::size_t i = 0; i + 3 <= all.size(); ++i) {
    std::cout << mean(all.subspan(i, 3)) << ' '; // 3-day window, no copy
  }
  std::cout << '\n';
} // prints: 101 102.667 104.333
