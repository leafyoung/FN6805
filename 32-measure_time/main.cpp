// https://github.com/leafyoung/FN6805/tree/main/32-measure_time

#include <chrono>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;
using namespace std::chrono;

// Try: change the parameter to const vector<int>& x and run again
// volatile read: stops the optimizer from removing the copy
void test_value_copy(vector<int> x) { [[maybe_unused]] volatile int v{x[0]}; }

int main() {
  vector<int> xx(1'000'000ull, 1);
  auto start = steady_clock::now();
  for (int i = 0; i < 1'000; ++i) {
    test_value_copy(xx);
  }
  auto end = steady_clock::now();
  auto us = duration_cast<microseconds>(end - start).count();
  cout << fixed << setprecision(2);
  cout << "1000 calls: " << static_cast<double>(us) << " us\n";
}
