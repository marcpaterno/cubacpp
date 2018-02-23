#include "cuba.h"
#include "cubacpp/arity.hh"

#include <algorithm>
#include <array>
#include <iostream>
#include <tuple>

namespace cubacpp {

  namespace detail {
    // The function template integrand is to be used, in conjunction with a
    // user-supplied class F, to provide the C-function to be passed to one of
    // the CUBA library's integration routines.
    template <class F>
    int integrand(int const*, double const*, int const*, double* f, void*);

    template <class F>
    struct integrand_traits {
      static constexpr auto ndim = cubacpp::util::arity<F>();
    };
  }

  struct integration_result {
    int status;
    double value;
    double error;
    double prob;

    bool
    converged() const
    {
      return status == 0;
    };
  };

  std::ostream&
  operator<<(std::ostream& os, integration_result const& r)
  {
    os << "Status: " << r.status << " value: " << r.value << " +/- " << r.error
       << " prob: " << r.prob;
    return os;
  }

  template <class F>
  integration_result
  CuhreIntegrate(F const& f,
                 double epsrel,
                 double epsabs,
                 int flags = 0,
                 int mineval = 0,
                 int maxeval = 50000,
                 int key = -1)
  {
    // If key was not specified, deduce the highest order we can use based on
    // the dimensionality of the integrand.
    if (key < 0) {
      switch (detail::integrand_traits<F>::ndim) {
        case 1:
        case 2:
          key = 13;
          break;
        case 3:
          key = 11;
          break;
        default:
          key = 9;
      }
    }
    integrand_t igrand = detail::integrand<F>;
    constexpr int nvec = 1;
    int nregions = 0;
    int neval = 0;
    int fail = 0;
    double val = 0.0;
    double err = 0.0;
    double prob = 0.0;
    Cuhre(detail::integrand_traits<F>::ndim,
          1,
          igrand,
          (void*)&f,
          nvec,
          epsrel,
          epsabs,
          flags,
          mineval,
          maxeval,
          key,
          nullptr,
          nullptr,
          &nregions,
          &neval,
          &fail,
          &val,
          &err,
          &prob);
    return {fail, val, err, prob};
  }

  template <class F>
  integration_result
  VegasIntegrate(F const& f,
                 double epsrel,
                 double epsabs,
                 int flags = 0,
                 int mineval = 0,
                 int maxeval = 50000,
                 int nstart = 1000,
                 int nincrease = 500,
                 int nbatch = 1000)
  {
    integrand_t igrand = detail::integrand<F>;
    constexpr int nvec = 1;
    int neval = 0;
    int fail = 0;
    double val = 0.0;
    double err = 0.0;
    double prob = 0.0;
    Vegas(detail::integrand_traits<F>::ndim,
          1,
          igrand,
          (void*)&f,
          nvec,
          epsrel,
          epsabs,
          flags,
          0, // seed
          mineval,
          maxeval,
          nstart,
          nincrease,
          nbatch,
          0,
          nullptr,
          nullptr,
          &neval,
          &fail,
          &val,
          &err,
          &prob);
    return {fail, val, err, prob};
  }

  template <class F>
  int
  detail::integrand(int const* ndim,
                    double const x[],
                    int const* ncomp,
                    double f[],
                    void* obj)
  {
    if (*ndim != detail::integrand_traits<F>::ndim)
      return -999;
    std::array<double, detail::integrand_traits<F>::ndim> args;
    std::copy(x, x + detail::integrand_traits<F>::ndim, args.begin());
    F const fcn = *reinterpret_cast<F const*>(obj);
    *f = std::apply(fcn, args);
    return 0;
  }
}
