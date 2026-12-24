// https://github.com/leafyoung/FN6805/tree/main/52-stl
// lec05 slides "search - all matches", "Sum of products of two ranges"
// and "Recipe: random equivalence test".
#include "tests.h"
#include <algorithm>
#include <iostream>
#include <iterator>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

void test_search_all() {
  cout << "\n\n====" << __FUNCTION__ << "====\n";

  vector<int> v{1, 1, 1, 0, 1, 1, 1, 1};
  vector<int> u{1, 1, 1};
  auto it = search(v.begin(), v.end(), u.begin(), u.end());
  while (it != v.end()) {
    cout << (it - v.begin()) << ' ';
    it = search(it + 1, v.end(), u.begin(), u.end()); // overlaps count
  }
  cout << '\n'; // 0 4 5
}

void test_sum_of_products() {
  cout << "\n\n====" << __FUNCTION__ << "====\n";

  vector<double> cf{2.0, 2.0, 102.0};  // cash flows
  vector<double> df{0.98, 0.96, 0.94}; // discount factors
  // 1. transform into a temporary vector, then accumulate
  vector<double> pv_i(cf.size());
  transform(cf.begin(), cf.end(), df.begin(), pv_i.begin(),
            [](double c, double d) { return c * d; });
  double pv1 = accumulate(pv_i.begin(), pv_i.end(), 0.0);
  // 2. inner_product does both steps
  double pv2 = inner_product(cf.begin(), cf.end(), df.begin(), 0.0);
  cout << pv1 << ' ' << pv2 << '\n'; // 99.76 99.76
}

vector<double> doubled(const vector<double> &v) {     // old: the loop as given
  vector<double> out;
  for (auto x : v) { out.push_back(2 * x); }
  return out;
}
vector<double> doubled_new(const vector<double> &v) { // new: no raw loop
  vector<double> out;
  transform(v.begin(), v.end(), back_inserter(out),
            [](double x) { return 2 * x; });
  return out;
}

void test_doubled() {
  cout << "\n\n====" << __FUNCTION__ << "====\n";

  seed_seq seed{90128, 43021, 89427};
  auto mtgen = mt19937_64{seed};
  uniform_real_distribution<> urd(-100.0, 100.0);
  for (int k = 0; k < 1000; ++k) { // 1000 random cases
    vector<double> v(10);          // each of length 10
    generate(v.begin(), v.end(), [&mtgen, &urd]() { return urd(mtgen); });
    if (doubled(v) != doubled_new(v)) {
      throw logic_error("mismatch in case " + to_string(k));
    }
  }
  cout << "1000 cases: same results\n";
}
