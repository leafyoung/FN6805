// https://github.com/leafyoung/FN6805/tree/main/63-seeded_simulation
// lec06 "Recipe: seeded simulation with N trials"

#include <iomanip>
#include <iostream>
#include <random>
using namespace std;

// One trial: at step k = 1..10 draw j in [1, k]; count the steps where j == k.
int count_hits(mt19937_64 &mtgen) {
  int hits = 0;
  for (int k = 1; k <= 10; ++k) {
    uniform_int_distribution<> ud(1, k); // the range changes: make a new one
    if (ud(mtgen) == k) { ++hits; }
  }
  return hits;
}

int main() {
  seed_seq seed{90128, 43021, 89427};
  auto mtgen = mt19937_64{seed}; // seed once, pass by reference
  const int n_trials = 10000;
  int total = 0, at_least_4 = 0;
  for (int t = 0; t < n_trials; ++t) {
    const int hits = count_hits(mtgen);
    total += hits;
    if (hits >= 4) { ++at_least_4; }
  }
  cout << fixed << setprecision(3)
       << "mean hits: " << static_cast<double>(total) / n_trials << '\n'
       << "P(hits >= 4): " << static_cast<double>(at_least_4) / n_trials << '\n';
}
