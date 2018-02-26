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

  // All integration functions in cubacpp return an object of type
  // integration_result. This object contains the output of the
  // underlying CUBA integration routine called.

  struct integration_result {
    double value;    // the best estimate of the integral
    double error;    // the estimated uncertainty of the integral
    double prob;     // the chisquared probability; see CUBA docs
    long long neval; // the number of integrand evalutions used
    int status;      // 0 indicates convergence, anything else failure

    bool
    converged() const
    {
      return status == 0;
    };
  };

  std::ostream&
  operator<<(std::ostream& os, integration_result const& r)
  {
    os << "Value: " << r.value << " +/- " << r.error << " prob: " << r.prob
       << " neval: " << r.neval << " status: " << r.status;
    return os;
  }

  template <class F>
  integration_result
  SuaveIntegrate(F const& f,
                 double epsrel,
                 double epsabs,
                 int flags = 0,
                 long long mineval = 0,
                 long long maxeval = 50000,
                 long long nstart = 1000,
                 long long nnew = 1000,
                 long long nmin = 2,
                 double flatness = 25)
  {
    integrand_t igrand = detail::integrand<F>;
    constexpr int nvec = 1;
    int nregions = 0;
    long long neval = 0;
    int fail = 0;
    double val = 0.0;
    double err = 0.0;
    double prob = 0.0;
    llSuave(detail::integrand_traits<F>::ndim,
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
            nnew,
            nmin,
            flatness,
            nullptr,
            nullptr,
            &nregions,
            &neval,
            &fail,
            &val,
            &err,
            &prob);
    return {val, err, prob, neval, fail};
  }

  template <class F>
  integration_result
  CuhreIntegrate(F const& f,
                 double epsrel,
                 double epsabs,
                 int flags = 0,
                 long long mineval = 0,
                 long long maxeval = 50000,
                 int key = -1)
  {
    // If key was not specified, deduce the highest order we can use based on
    // the dimensionality of the integrand.
    constexpr auto N = detail::integrand_traits<F>::ndim;
    static_assert(N >= 2,
                  "Cuhre requires 2 or more dimension in the integrand");
    if (key < 0) {
      switch (N) {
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
    if (key != 7 && key != 9 && key != 11 && key != 13)
      return {0., 0., 0., 0, -2};
    integrand_t igrand = detail::integrand<F>;
    constexpr int nvec = 1;
    int nregions = 0;
    long long neval = 0;
    int fail = 0;
    double val = 0.0;
    double err = 0.0;
    double prob = 0.0;
    llCuhre(detail::integrand_traits<F>::ndim,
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
    return {val, err, prob, neval, fail};
  }

  template <class F>
  integration_result
  VegasIntegrate(F const& f,
                 double epsrel,
                 double epsabs,
                 int flags = 0,
                 long long mineval = 0,
                 long long maxeval = 50000,
                 long long nstart = 1000,
                 long long nincrease = 500,
                 long long nbatch = 1000)
  {
    integrand_t igrand = detail::integrand<F>;
    constexpr int nvec = 1;
    long long neval = 0;
    int fail = 0;
    double val = 0.0;
    double err = 0.0;
    double prob = 0.0;
    llVegas(detail::integrand_traits<F>::ndim,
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
    return {val, err, prob, neval, fail};
  }

  struct Vegas {
    int flags = 0;
    long long int mineval = 0;
    long long int maxeval = 50000;
    long long nstart = 1000;
    long long nincrease = 500;
    long long nbatch = 1000;

    template <class F>
    integration_result
    integrate(F const& f, double epsrel, double epsabs) const {
      return VegasIntegrate(f, epsrel, epsabs, flags, mineval, maxeval, nstart, nincrease, nbatch);
    }
  };

  template <size_t N>
  std::array<double, N>
  to_array(double const* x)
  {
    std::array<double, N> res;
    for (size_t i = 0; i < N; ++i)
      res[i] = x[i];
    return res;
  }

  template <class F>
  int
  detail::integrand(int const* ndim,
                    double const x[],
                    int const* ncomp,
                    double f[],
                    void* obj)
  {
    constexpr auto N = detail::integrand_traits<F>::ndim;
    if (*ndim != N)
      return -999;
    F const fcn = *reinterpret_cast<F const*>(obj);
    *f = std::apply(fcn, to_array<N>(x));
    return 0;
  }
}
