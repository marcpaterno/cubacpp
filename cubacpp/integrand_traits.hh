#ifndef CUBACPP_INTEGRAND_TRAITS_HH
#define CUBACPP_INTEGRAND_TRAITS_HH

#include "cubacpp/arity.hh"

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
}
#endif
