#pragma once

#include "global.h"
#include <string>
using namespace std;

auto bond_price_ytm(const FixedRateBond& frb);

auto test_print_bond_price_ytm(const FixedRateBond& frb);

void test_bond_price_ytm();
