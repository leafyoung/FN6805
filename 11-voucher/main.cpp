// https://github.com/leafyoung/FN6805/tree/main/11-voucher
// lec01 "Walk-through: SG Voucher data model", steps 1-6.
// Each step sits in its own { } block so the slide's names can be reused.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 1. How to represent each voucher?
struct Voucher {
  int value;
};

// 2. How to represent each household?
struct Household {
  long long id;
  string address;
};

// 3. How to represent each household's vouchers?
struct HouseholdVouchers {
  long long id;
  vector<Voucher> vouchers;
  int balance;
};

// 4. How to issue vouchers to a household?
using HouseholdID = long long;
// A new version
struct HouseholdVouchersV2 {
  HouseholdID id;
  vector<Voucher> vouchers;
  int balance;
  bool issued;
  int issued_amount;
};
// How do we declare and initialize it?

// 5. How to spend vouchers?
// A new version
struct VoucherV2 {
  int value;
  bool spent = false;
};

// 6. Improve Voucher's value with enum class
enum class VoucherValue {
  ONE = 1, TWO = 2, FIVE = 5, TEN = 10 };

struct VoucherV3 {
  VoucherValue value;
  bool spent = false;
};

int main() {
  { // step 1
    Voucher v1{2};

    // FIXME: non-standard value is allowed
    // how to prevent this?
    Voucher v2{12};
    cout << v1.value << ", " << v2.value << '\n'; // 2, 12
  }

  { // step 2
    Household h{1234, "Nanyang Hill"};
    cout << h.id << ' ' << h.address << '\n'; // 1234 Nanyang Hill
  }

  { // step 3: nested {} initializes the vector and each Voucher
    HouseholdVouchers hv{1234, {{2}, {5}}, 7};
    cout << hv.vouchers.back().value << '\n'; // 5
  }

  { // step 5
    VoucherV2 v1{2};
    VoucherV2 v2{2, false}; // same value as above, but explicit initialization
    cout << v1.spent << ", " << v2.spent << '\n'; // 0, 0
  }

  { // step 6
    VoucherV3 v4{VoucherValue::FIVE};
    cout << static_cast<int>(v4.value) << ", "
         << (static_cast<int>(v4.value) == 3) << '\n'; // 5, 0
  }
}
