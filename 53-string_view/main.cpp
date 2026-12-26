// https://github.com/leafyoung/FN6805/tree/main/53-string_view
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
// The returned views point into the caller's text.
std::vector<std::string_view> split(std::string_view line, char sep) {
  std::vector<std::string_view> fields;
  while (true) {
    const auto pos = line.find(sep);
    fields.push_back(line.substr(0, pos)); // npos: the rest of the line
    if (pos == std::string_view::npos) break;
    line.remove_prefix(pos + 1);
  }
  return fields;
}

int main() {
  const std::string row{"AAPL,2026-09-11,101.25,1500"}; // made-up data
  const auto f = split(row, ',');
  const double price = std::stod(std::string{f.at(2)});
  const long long volume = std::stoll(std::string{f.at(3)});
  const double notional = price * static_cast<double>(volume);
  std::cout << std::fixed << std::setprecision(2)
            << f.at(0) << ' ' << f.at(1) << ' ' << notional << '\n';
} // prints: AAPL 2026-09-11 151875.00
