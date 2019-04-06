#ifndef CUBACPP_CUHRE_HH
#define CUBACPP_CUHRE_HH

#include "cuba.h"
#include "cubacpp/arity.hh"
#include "cubacpp/integrand.hh"
#include "cubacpp/integrand_traits.hh"
#include "cubacpp/integration_result.hh"
#include "cubacpp/integration_volume.hh"
#include <optional>

namespace cubacpp {

  namespace cuhre_private {
    // Adjust the user-supplied 'key' to one of the values allowed by CUHRE.
    std::optional<int>
    adjust_key(int key, int N)
    {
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
      if (key == 7 || key == 9 || key == 11 || key == 13)
        return {key};
      return {};
    }
  } // cuhre_private

  template <typename F>
  auto
  CuhreIntegrate(F const& f,
                 double epsrel,
                 double epsabs,
                 IntegrationVolume<cubacpp::arity<F>()> /* vol */ = {},
                 int flags = 0,
                 long long mineval = 0,
                 long long maxeval = 50000,
                 int key = -1)
  {
    using results_t =
      typename detail::integrand_traits<F>::integration_results_type;

    // If key was not specified, deduce the highest order we can use based on
    // the dimensionality of the integrand.
    constexpr auto N = detail::integrand_traits<F>::ndim;
    static_assert(N >= 2, "Integrand dimension must be two or more");
    auto maybe_key = cuhre_private::adjust_key(key, N);
    if (!maybe_key)
      return results_t{};

    integrand_t igrand = detail::integrand<F>;
    constexpr int nvec = 1;
    auto res = detail::default_construct(f);
    auto [nc, pvals, perrs, pprobs] = detail::make_cuba_args(f, res);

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
            *maybe_key,
            nullptr,
            nullptr,
            &res.nregions,
            &res.neval,
            &res.status,
            pvals,
            perrs,
            pprobs);
    return res;
  }

  struct Cuhre {
    int flags = 0;
    long long int mineval = 0;
    long long int maxeval = 50000;
    int key = -1;

    template <typename F>
    auto
    integrate(F const& f, double epsrel, double epsabs) const
    {
      IntegrationVolume<cubacpp::arity<F>()> unitvolume;
      return CuhreIntegrate(
        f, epsrel, epsabs, unitvolume, flags, mineval, maxeval, key);
    }

    template <typename F>
    auto
    integrate(F const& f,
              double epsrel,
              double epsabs,
              IntegrationVolume<cubacpp::arity<F>()> volume) const
    {
      return CuhreIntegrate(
        f, epsrel, epsabs, volume, flags, mineval, maxeval, key);
    }
  };
}

#endif
