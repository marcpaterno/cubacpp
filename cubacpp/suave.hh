#ifndef CUBACPP_SUAVE_HH
#define CUBACPP_SUAVE_HH

#include "cuba.h"
#include "cubacpp/arity.hh"
#include "cubacpp/integrand.hh"
#include "cubacpp/integrand_traits.hh"
#include "cubacpp/integration_result.hh"

namespace cubacpp {

  template <typename F>
  integration_results<detail::ncomp<F>()>
  SuaveIntegrate(F const& f,
                 double epsrel,
                 double epsabs,
                 int flags = 0,
                 long long mineval = 0,
                 long long maxeval = 50000,
                 long long nnew = 1000,
                 long long nmin = 2,
                 double flatness = 25)
  {
    integrand_t igrand = detail::integrand<F>;
    constexpr int nvec = 1;
    int nregions = 0;
    long long neval = 0;
    int fail = 0;
    using function_return_type =
      typename detail::integrand_traits<F>::function_return_type;
    function_return_type val{};
    function_return_type err{};
    function_return_type prob{};
    llSuave(detail::integrand_traits<F>::ndim,
            detail::ncomp<F>(),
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
            (double*)&val,
            (double*)&err,
            (double*)&prob);
    return {val, err, prob, neval, nregions, fail};
  }

  struct Suave {
    int flags = 0;
    long long int mineval = 0;
    long long int maxeval = 50000;
    long long int nnew = 1000;
    long long int nmin = 2;
    double flatness = 25.0;

    template <typename F>
    integration_results<detail::ncomp<F>()>
    integrate(F const& f, double epsrel, double epsabs) const
    {
      return SuaveIntegrate(
        f, epsrel, epsabs, flags, mineval, maxeval, nnew, nmin, flatness);
    }
  };
}

#endif
