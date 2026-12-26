// https://github.com/leafyoung/FN6805/tree/main/66-dual_number
#include <iomanip>
#include <iostream>
struct Dual { double val, der; }; // value, derivative w.r.t. yield
Dual operator+(Dual a, Dual b) { return {a.val + b.val, a.der + b.der}; }
Dual operator*(Dual a, Dual b) {
  return {a.val * b.val, a.der * b.val + a.val * b.der};
}
Dual reciprocal(Dual a) { return {1 / a.val, -a.der / (a.val * a.val)}; }
Dual bond_price(double face, double coupon, int years, Dual y) {
  const Dual d = reciprocal(Dual{1, 0} + y); // one-year discount factor
  Dual df{1, 0}, price{0, 0};
  for (int t = 1; t <= years; ++t) { // annual coupons
    df = df * d;
    const double cf = face * coupon + (t == years ? face : 0.0);
    price = price + Dual{cf, 0} * df;
  }
  return price;
}

double closed_form(double face, double coupon, int years, double y) {
  double df = 1, price = 0, weighted = 0;
  for (int t = 1; t <= years; ++t) {
    df /= 1 + y;
    const double cf = face * coupon + (t == years ? face : 0.0);
    price += cf * df;
    weighted += t * cf * df / (1 + y);
  }
  return weighted / price;
}

int main() {
  const Dual p = bond_price(100, 0.05, 3, Dual{0.05, 1}); // seed dy/dy = 1
  const double h = 1e-4; // one-sided bump
  const double up = bond_price(100, 0.05, 3, Dual{0.05 + h, 0}).val;
  std::cout << std::fixed << std::setprecision(6);
  std::cout << "price       " << p.val << '\n';
  std::cout << "AD          " << -p.der / p.val << '\n';
  std::cout << "closed form " << closed_form(100, 0.05, 3, 0.05) << '\n';
  std::cout << "bump        " << (p.val - up) / (h * p.val) << '\n';
  std::cout << "DV01        " << -p.der * 0.0001 << '\n';
}
