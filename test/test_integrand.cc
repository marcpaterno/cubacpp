#include "cubacpp/integrand.hh"
#include <cassert>

#define CATCH_CONFIG_MAIN
#include "catch.hpp"


// Test scalar integrand of one dimension.
void
test_1d()
{
  auto f1 = [](double x) { return 2. * x; };
  auto i1 = cubacpp::detail::integrand<decltype(f1)>;
  double res = 0.0;
  int const ndim = 1;
  double const x = 3.5;
  int const ncomp = 1;
  i1(&ndim, &x, &ncomp, &res, &f1);
  assert(res == 7.0);
}

// Test scalar integrand of two dimensions.
void
test_2d()
{
  auto f2 = [](double x, double y) { return x + y; };
  auto i2 = cubacpp::detail::integrand<decltype(f2)>;
  double res = 0.0;
  int const ndim = 2;
  double const x[] = {2.0, -3.0};
  int const ncomp = 1;
  i2(&ndim, x, &ncomp, &res, &f2);
  assert(res = -1.0);
}

// Test vector integrand of order two, of one dimension.
void
test_v1d()
{
  auto f = [](double x) { return std::array<double, 2>{{-x, x}}; };
  auto igrand = cubacpp::detail::integrand<decltype(f)>;
  double res[] = {0.0, 0.0};
  assert(sizeof(res) == 2 * sizeof(double));
  double const x = 5.0;
  int const ndim = 1;
  int const ncomp = 2;
  igrand(&ndim, &x, &ncomp, res, &f);
  assert(res[0] == -5.0);
  assert(res[1] == 5.0);
}

// Test vector integrand of order two, of three dimensions.
void
test_v3d()
{
  auto f = [](double x, double y, double z) {
    return std::array<double, 2>{{x + y, x + z}};
  };
  auto igrand = cubacpp::detail::integrand<decltype(f)>;
  double res[] = {0.0, 0.0};
  double const x[] = {1.0, 2.0, 3.0};
  int const ndim = sizeof(x) / sizeof(double);
  int const ncomp = sizeof(res) / sizeof(double);
  igrand(&ndim, x, &ncomp, res, &f);
  assert(res[0] == 3.0);
  assert(res[1] = 5.0);
}

//int
//main()
//{
//  test_1d();
//};
