// https://github.com/leafyoung/FN6805/tree/main/40-fib_recursion

#include <chrono>
#include <functional>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;
using namespace std::chrono;
using namespace std::placeholders;

constexpr long long factorial(int n) {
  if (n == 0)
    return 1;

  return n * factorial(n - 1);
}

using ull = unsigned long long;

ull fib_linear(int n) {
  vector<ull> fibonacci(n + 1, 1);
  for (size_t i = 2; i <= static_cast<size_t>(n); ++i) {
    fibonacci[i] = fibonacci[i - 1] + fibonacci[i - 2];
  }
  return fibonacci.back();
}

ull fib_recursive(int n) {
  if (n <= 1)
    return 1;
  return fib_recursive(n - 1) + fib_recursive(n - 2);
  // return (n <= 1) ? 1 : fib_recursive(n - 1) + fib_recursive(n - 2);
}

ull fib_recur_mem(int n) {
  // Sentinel 0 is safe: all valid Fibonacci values for n >= 0 are >= 1.
  const ull NOT_COMPUTED = 0;
  vector<ull> temp(n + 1, NOT_COMPUTED);

  // need a type, cannot use auto
  // NOT_COMPUTED is a constant, no need to capture it
  function<ull(int)> fib_internal = [&temp, &fib_internal](int n) {
    if (n <= 1)
      return 1ull;
    if (temp[n] != NOT_COMPUTED)
      return temp[n];
    temp[n] = fib_internal(n - 1) + fib_internal(n - 2);
    return temp[n];
  };
  return fib_internal(n);
}

// Time `runs` calls of fib_fun(n) with the Lecture 3 timing recipe.
void test_fib(const function<ull(int)>& fib_fun, int n, int runs = 1000) {
  ull sink = 0; // use the result: the optimizer keeps the calls
  auto start = steady_clock::now();
  for (int i = 0; i < runs; ++i) {
    sink += fib_fun(n);
  }
  auto end = steady_clock::now();
  auto us = duration_cast<microseconds>(end - start).count();
  cout << fixed << setprecision(2);
  cout << "fib(" << n << ") = " << sink / static_cast<ull>(runs) << ": "
       << runs << " calls in " << static_cast<double>(us) << " us\n";
}

int main() {
  {
    // warming up - 1st round
    test_fib(fib_linear, 3);
    test_fib(fib_recursive, 3);
    test_fib(fib_recur_mem, 3);

    // subsequent run is faster
    {
      test_fib(fib_linear, 3);
      test_fib(fib_recursive, 3);
      test_fib(fib_recur_mem, 3);
    }

    test_fib(fib_linear, 10);
    test_fib(fib_recursive, 10);
    test_fib(fib_recur_mem, 10);

    test_fib(fib_linear, 20);
    test_fib(fib_recursive, 20);
    test_fib(fib_recur_mem, 20);

    // naive recursion is slow from here on: time fewer calls
    test_fib(fib_linear, 30);
    test_fib(fib_recursive, 30, 10);
    test_fib(fib_recur_mem, 30);

    test_fib(fib_linear, 40);
    test_fib(fib_recursive, 40, 1);
    test_fib(fib_recur_mem, 40);

    test_fib(fib_linear, 45);
    test_fib(fib_recursive, 45, 1);
    test_fib(fib_recur_mem, 45);

    // slow for naive recursion (fib(50) still fits in ull; overflow starts at n=93)
    // test_fib(fib_linear, 50);
    // test_fib(fib_recursive, 50);
    // test_fib(fib_recur_mem, 50);
  }
}

void test_3072() {
  int x{3072};
  while (x % 2 == 0) {
    x /= 2;
    cout << x << '\n';
  }
  cout << x << '\n';
}
