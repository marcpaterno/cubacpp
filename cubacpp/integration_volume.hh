#ifndef CUBACPP_INTEGRATION_VOLUME_HH
#define CUBACPP_INTEGRATION_VOLUME_HH

#include "cubacpp/array.hh"
#include <algorithm>
#include <functional>
#include <iterator>

namespace range {
  // Transform the elements of range 'a' and range 'b', using the function f,
  // putting the results into 'c'.
  // It is expected that 'c' is the same length as 'a', and that 'b' is not
  // shorter than 'a'. The function 'f' must take one element from 'a', and
  // one from 'b', to yield an object of the right type to assign into 'c'.
  template <class A, class B, class C, class F>
  void
  transform(A const& a, B const& b, C& c, F&& f)
  {
    using namespace std;
    std::transform(
      cbegin(a), cend(a), cbegin(b), begin(c), std::forward<F&&>(f));
  }
}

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
    IntegrationVolume();

    IntegrationVolume(array_t const& lows, array_t const& highs);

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
}; // cubacpp

#endif