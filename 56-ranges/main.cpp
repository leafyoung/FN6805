// https://github.com/leafyoung/FN6805/tree/main/56-ranges
// C++20: set the project's C++ standard to C++20
#include <algorithm>
#include <iostream>
#include <iterator>
#include <ranges>
#include <vector>
int main() {
  std::vector<double> rates{4.8, 4.2, 4.6, 4.3}; // percent, made-up
  std::ranges::sort(rates);                      // no begin() / end()
  auto stressed = rates
      | std::views::filter([](double r) { return r > 4.25; })
      | std::views::transform([](double r) { return r - 0.5; });
  rates.back() = 5.0; // was 4.8; the view has computed nothing yet
  for (double r : stressed) std::cout << r << ' ';
  std::cout << '\n';
  std::vector<double> kept; // copy the results to keep them
  std::ranges::copy(stressed, std::back_inserter(kept));
  std::cout << kept.size() << '\n';
} // prints "3.8 4.1 4.5", then "3"
