#include "catch2/catch.hpp"
#include "cubacpp/cubacpp.hh"
#include "cubacpp/integration_volume.hh"

using cubacpp::array;

// fracerr returns the absolute value of the fractional error.
inline
double
fracerr(double actual, double expected)
{
  return std::abs((actual - expected) / expected);
}

class Integrand2D {
private:
public:
  Integrand2D(){};

  double
  operator()(double x, double y) const
  {
    return x * x + x * std::sin(7 * y);
  }
};

template <class F>
using iv_for = cubacpp::IntegrationVolume<cubacpp::util::arity<F>()> ;

TEST_CASE("default two-d volume")
{
  cubacpp::Cuhre cuhre;
  double const epsrel = 1.0e-6;
  double const epsabs = 1.0e-6;
  // Answer from Mathematica 11.3.0.0
  //   F[x_, y_] := x^2 + x  Sin [7 y]
  //   NIntegrate[F[x, y], {x, 0, 1}, {y, 0, 1}, PrecisionGoal -> 10,
  // WorkingPrecision -> 20]
  double answer = 0.35091174373737309007;
  Integrand2D my_integrand;
  iv_for<Integrand2D> unitvolume;
  auto res = cuhre.integrate(my_integrand, epsrel, epsabs, unitvolume);
  CHECK(res.value == Approx(answer).epsilon(epsrel));
  CHECK(fracerr(res.value, answer) < epsrel);
  CHECK(res.neval < 10000);
  CHECK(res.status == 0);
}

TEST_CASE("non-default two-d volume")
{
  cubacpp::Cuhre cuhre;
  double const epsrel = 1.0e-6;
  double const epsabs = 1.0e-6;

  // Answer from Mathematica 11.3.0.0
  // F[x_, y_] := x^2 + x  Sin [7 y]
  //  NIntegrate[F[x, y], {x, 1, 5}, {y, -7, 1}, PrecisionGoal -> 10,
  // WorkingPrecision -> 20]
  double answer = 329.88956430563866514;
  Integrand2D my_integrand;
  array<2> lows = {1.0, -7.0};
  array<2> highs = {5.0, 1.0};
  iv_for<Integrand2D> vol(lows, highs);
  auto res = cuhre.integrate(my_integrand, epsrel, epsabs, vol);
  CHECK(res.value == Approx(answer).epsilon(epsrel));
  CHECK(fracerr(res.value, answer) < epsrel);
  CHECK(res.neval < 10000);
  CHECK(res.status == 0);
}

TEST_CASE("three-d volume") {}

TEST_CASE("integration volume has too few dimensions") {}

TEST_CASE("integration volume has too many dimensions") {}