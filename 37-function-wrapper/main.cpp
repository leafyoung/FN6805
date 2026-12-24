// https://github.com/leafyoung/FN6805/tree/main/37-function-wrapper

// Lecture 4: std::function (function wrapper), lambdas, and prepare().

#include <algorithm>
#include <functional>
#include <iostream>
using namespace std;

double payoff_call(double S, double K) { return max(S - K, 0.0); }
double payoff_put(double S, double K) { return max(K - S, 0.0); }

// std::function (function wrapper) as an input parameter
double apply_payoff(double S, double K,
                    function<double(double, double)> payoff) {
  return payoff(S, K);
}

enum class OptionType { Call, Put };

// No branching here: just apply whatever payoff it receives
double price_option(function<double(double)> payoff_func, double S) {
  return payoff_func(S);
}

auto prepare(OptionType option_type, double K) {
  // Decide ONCE, at the start of the pipeline
  function<double(double)> payoff_func;
  if (option_type == OptionType::Call)
    payoff_func = [K](double S) { return payoff_call(S, K); };
  else
    payoff_func = [K](double S) { return payoff_put(S, K); };
  return payoff_func;
}

int main() {
  cout << apply_payoff(100, 120, payoff_call) << '\n'; // 0
  cout << apply_payoff(100, 120, payoff_put) << '\n';  // 20

  // lambdas defined inside a function
  const function<double(double, double)> payoff_call_l =
    [](double S, double K) { return max(S - K, 0.0); };
  // `auto` deduces the lambda's own closure type
  const auto payoff_put_l =
    [](double S, double K) { return max(K - S, 0.0); };
  cout << apply_payoff(130, 120, payoff_call_l) << '\n'; // 10
  cout << apply_payoff(130, 120, payoff_put_l) << '\n';  // 0

  const auto call_120 = prepare(OptionType::Call, 120);
  const auto put_120 = prepare(OptionType::Put, 120);
  cout << price_option(call_120, 150) << '\n'; // 30
  cout << price_option(put_120, 150) << '\n';  // 0
}
