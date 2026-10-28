#pragma once

#include <tuple>
#include <vector>
using namespace std;

using RateCurve = vector<tuple<int, double>>;

const RateCurve IC{{41082, 0.0}, // NOLINT(bugprone-throwing-static-initialization) constant teaching curve; initializer cannot actually throw
                   {41083, 0.344720594377147},
                   {41085, 0.344720594377147},
                   {41092, 0.368368772605730},
                   {41116, 0.525570772180778},
                   {41146, 0.589858326742378},
                   {41179, 0.741119832110955},
                   {41188, 0.696749901029990},
                   {41278, 0.806659936532139},
                   {41368, 0.884475547507158},
                   {41461, 0.941966915221572},
                   {41552, 0.992016219922792},
                   {41649, 1.04351212131796},
                   {41816, 1.34312007757781},
                   {42181, 1.59973094475305},
                   {42546, 1.86320995459478},
                   {42911, 2.11609386013679},
                   {43279, 2.34400261226439},
                   {43643, 2.53599931753348},
                   {44007, 2.70067752825491},
                   {44372, 2.83822638195572},
                   {44738, 2.95830187616262},
                   {45470, 3.16075166306880},
                   {46564, 3.33878283257801},
                   {48390, 3.40297375743186},
                   {50216, 3.29434168467002},
                   {52043, 3.11704336212427}};

double get_df(const int start, const int end, const RateCurve &ic,
              const int today, const double ic_spread);

double interpolate(const vector<int> &xs, const vector<double> &ys,
                   const int x0, const double ic_spread);

void test_get_df();
