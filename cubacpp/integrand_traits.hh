#ifndef CUBACPP_INTEGRAND_TRAITS_HH
#define CUBACPP_INTEGRAND_TRAITS_HH

#include "cubacpp/arity.hh"
#include "cubacpp/integration_result.hh"
#include <array>
#include <tuple> // for std::apply
#include <vector>

namespace cubacpp {

  namespace detail {
    // The function template integrand is to be used, in conjunction with a
    // user-supplied class F, to provide the C-function to be passed to one of
    // the CUBA library's integration routines.
    template <typename F>
    int integrand(int const*, double const*, int const*, double* f, void*);

    template <typename>
    struct irt_helper;

    template <>
    struct irt_helper<std::vector<double>> {
      using type = integration_results_v;
    };

    template <>
    struct irt_helper<double> {
      using type = integration_result;
    };

    template <std::size_t N>
    struct irt_helper<std::array<double, N>> {
      using type = integration_results<N>;
    };

    // integrand_traits<F> provides information about the callable type
    // F. The static data member 'ndim' reports the number of arguments
    // of the callable object (the dimensionality of the integral to be
    // calculated). The nested type 'function_return_type' reports the return
    // type of the call. Expected types are 'double', or 'std::array<double, N>'
    // for any positive integral N.
    template <typename F>
    struct integrand_traits {
      static constexpr auto ndim = cubacpp::util::arity<F>();
      using function_return_type =
        decltype(std::apply(std::declval<F>(), std::array<double, ndim>()));
      using integration_results_type =
        typename irt_helper<function_return_type>::type;
    };

    template <typename F>
    constexpr std::size_t
    ncomp()
    {
      return sizeof(typename integrand_traits<F>::function_return_type) / sizeof(double);
    };

  }
}
#endif
