#ifndef CUBACPP_CUHRE_HH
#define CUBACPP_CUHRE_HH

#include "cuba.h"
#include "cubacpp/arity.hh"
#include "cubacpp/integrand.hh"
#include "cubacpp/integrand_traits.hh"
#include "cubacpp/integration_result.hh"

namespace cubacpp {

  // TODO: Remove the code duplication between CuhreIntegrate_v and
  // CurheIntegrate.
  template <typename F>
  auto
  CuhreIntegrate_v(F const& f,
                   double epsrel,
                   double epsabs,
                   int flags = 0,
                   long long mineval = 0,
                   long long maxeval = 50000,
                   int key = -1)
  {
    using results_type =
      typename detail::integrand_traits<F>::integration_results_type;
    // If key was not specified, deduce the highest order we can used based on
    // the dimenstionality of the integrand.
    constexpr auto N = detail::integrand_traits<F>::ndim;
    static_assert(N >= 2,
                  "Cuhre requires and integrand dimension of two or more");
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
    if (key != 7 && key != 9 && key != 11 && key != 13) {
      results_type res;
      res.status = -2;
      return res;
    }
    integrand_t igrand = detail::integrand<F>;
    constexpr int nvec = 1;

    auto res = detail::default_construct(f);

    std::size_t const nc = [](auto f) {
      if constexpr (std::is_same_v<typename detail::integrand_traits<decltype(
                                     f)>::function_return_type,
                                   std::vector<double>>) {
        return detail::runtime_ncomp(f);
      } else {
        return detail::ncomp<F>();
      }
    }(f);

    llCuhre(detail::integrand_traits<F>::ndim,
            nc,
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
            &res.nregions,
            &res.neval,
            &res.status,
            (double*)res.value.data(),
            (double*)res.error.data(),
            (double*)res.prob.data());
    return res;
  }

  template <typename F>
  auto
  CuhreIntegrate(F const& f,
                 double epsrel,
                 double epsabs,
                 int flags = 0,
                 long long mineval = 0,
                 long long maxeval = 50000,
                 int key = -1)
  {
    using results_type =
      typename detail::integrand_traits<F>::integration_results_type;

    // If key was not specified, deduce the highest order we can use based on
    // the dimensionality of the integrand.
    constexpr auto N = detail::integrand_traits<F>::ndim;
    static_assert(N >= 2,
                  "Cuhre requires an integrand dimension of two or more");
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
    if (key != 7 && key != 9 && key != 11 && key != 13) {
      results_type res;
      res.status = -2;
      return res;
    }
    integrand_t igrand = detail::integrand<F>;
    constexpr int nvec = 1;

    auto res = detail::default_construct(f);

    std::size_t const nc = [](auto f) {
      if constexpr (std::is_same_v<typename detail::integrand_traits<decltype(
                                     f)>::function_return_type,
                                   std::vector<double>>) {
        return detail::runtime_ncomp(f);
      } else {
        return detail::ncomp<F>();
      }
    }(f);

    llCuhre(detail::integrand_traits<F>::ndim,
            nc,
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
            &res.nregions,
            &res.neval,
            &res.status,
            (double*)&res.value,
            (double*)&res.error,
            (double*)&res.prob);
    return res;
  }

  struct Cuhre {
    int flags = 0;
    long long int mineval = 0;
    long long int maxeval = 50000;
    int key = -1;

    template <typename F>
    integration_results<detail::ncomp<F>()>
    integrate(F const& f, double epsrel, double epsabs) const
    {
      return CuhreIntegrate(f, epsrel, epsabs, flags, mineval, maxeval, key);
    }
  };

  struct Cuhre_v {
    int flags = 0;
    long long int mineval = 0;
    long long int maxeval = 50000;
    int key = -1;

    template <typename F>
    integration_results_v
    integrate(F const& f, double epsrel, double epsabs) const
    {
      return CuhreIntegrate_v(f, epsrel, epsabs, flags, mineval, maxeval, key);
    }
  };
}

#endif
