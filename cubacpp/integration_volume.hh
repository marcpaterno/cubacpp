#ifndef CUBACPP_INTEGRATION_VOLUME_HH
#define CUBACPP_INTEGRATION_VOLUME_HH

#include "cubacpp/array.hh"
#include <algorithm>
#include <functional>
#include <iterator>

namespace cubacpp {

  // IntegrationVolume<N> describes the a hyper-rectangular volume of
  // integration in N dimensions.
  template <std::size_t N>
  class IntegrationVolume {
    using array_t = array<N>;
    array_t lows_;
    array_t highs_;
    array_t ranges_;
    double jacobian_;

  public:
    // The default integration volume is the unit hypercube.
    IntegrationVolume();

    // Create an integration volume in which the i'th variable ranges from
    // 'lows[i]' to 'highs[i]'. For each i, lows[i] must be less than highs[i].
    IntegrationVolume(array_t const& lows, array_t const& highs);

    // The jacobian of the transformation is the volume of the hyperrectangle.
    double jacobian() const;

    array_t transform(array_t const& in) const;
  };

  template <std::size_t N>
  IntegrationVolume<N>::IntegrationVolume(array_t const& l, array_t const& h)
    : lows_{l}, highs_{h}, ranges_{h - l}
  {}

  template <std::size_t N>
  IntegrationVolume<N>::IntegrationVolume() : lows_{}, highs_{}, ranges_{}
  {
    lows_.fill(1.0);
    ranges_.fill(1.0);
  }

  template <std::size_t N>
  double
  IntegrationVolume<N>::jacobian() const
  {
    return jacobian_;
  }

  template <std::size_t N>
  typename IntegrationVolume<N>::array_t
  IntegrationVolume<N>::transform(array_t const& in) const
  {
    array_t result;
#pragma omp simd
    for (std::size_t i = 0; i != N; ++i) {
      result[i] = ranges_[i] * in[i] + lows_[i];
    }
    return result;
  }

  // for calculating the type of the integration volume suitable for use
  // with a callable object of type F.
  template <typename F>
  struct integration_volume_for {
    using type = IntegrationVolume<arity<F>()>;
  };

  // helper type, to reduce typing.
  template <typename F>
  using integration_volume_for_t = typename integration_volume_for<F>::type;
} // cubacpp

#endif