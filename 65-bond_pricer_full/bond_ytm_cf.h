#pragma once
#include <string>
#include <vector>
using namespace std;

#include "global.h"
#include "global_more.h"

auto cashflow_duration(const vector<double> &cf, double yield,
                       int payment_count);

auto bond_price_ytm_cf(const FixedRateBond& frb);
auto bond_price_ytm_cf(FloatingRateBond frb);
auto bond_price_ytm_cf(const AmortizationBond& frb);

auto test_bond_price_ytm_cf(const FixedRateBond& frb);
auto test_bond_price_ytm_cf(const FloatingRateBond& frb);
auto test_bond_price_ytm_cf(const AmortizationBond& frb);

void test_bond_price_ytm_cf();
