#include <array>
#include <iostream>
#include <cmath>
#include <tuple>
#include "cubacpp/cubacpp.hh"


// MyFunc is an example of a user-defined function to be integrated. It to be
// written as either a class or a struct. It must have const member function
// operator(), the function call operator, which takes one or more doubles (or
// types that can be converted to doubles).

class  MyFunc {
  public:
    explicit MyFunc(double mul) : multiplier(mul) { };
  
  double
  operator()(double x, double y) const
  {
    return multiplier * x * y * (x + y);
  }

  private:
    double multiplier;
};

double freefun(double x, double y) { return 3. * x * y * (x+y); };

// Here is an example main program that exercises our integration routines.
int
main()
{
  // We tell CUBA not to use mutiple processes. We intend our wrappers to be
  // used in MPI program, so parallelization through CUBA's internal forking
  // mechanism would cause conflicts with MPI.
  cubacores(0, 0);
  
  MyFunc ff{3.0};
  
  double constexpr epsrel = 1.0e-3;   // relative error goal
  double constexpr epsabs = 1.0e-12;  // absolute error goal
  
  std::cout << std::scientific; // control output formatting of floating-point.

  // Our integration functions return a convergence status code, a value for the
  // integral, an uncertaintly, and a "chi-squared probability". We can unpack
  // them all on one line, using a "structured binding".
  auto [val, err, prob, neval, status] = cubacpp::VegasIntegrate(ff, epsrel, epsabs);
  std::cout << "Vegas\n";
  std::cout << "Value: " << val << " +/- " << err
            << " prob: " << prob << " neval: " << neval
            << " status: " << status << std::endl;

  // We can also just capture the integration_results struct as one object.
  auto res = cubacpp::CuhreIntegrate(ff, epsrel, epsabs);
  std::cout << "Cuhre has " << (res.converged() ? "" : "not ")
            << "converged.\n";
  std::cout << res << std::endl;
  
  // We can express the same integrand in a lambda expression, and pass it to
  // the integration routines.
  auto res2 = cubacpp::CuhreIntegrate([](double x, double y) { return 3.*x*y*(x+y); }, epsrel, epsabs);
  std::cout << res2 << std::endl;
  auto res3 = cubacpp::CuhreIntegrate(&freefun, epsrel, epsabs);
  std::cout << res3 << std::endl;

  auto hard = [](double x, double y, double z) { 
    auto arg = x + y*y + z*z*z;
    return 1.0/std::sqrt(arg)/1.088500561118898;
  };
  std::cout << cubacpp::VegasIntegrate(hard, 1.e-6, epsabs, 0, 0, 1000*1000) << std::endl;
  std::cout << cubacpp::CuhreIntegrate(hard, 1.e-6, epsabs, 0, 0, 1000*1000) << std::endl;
}

