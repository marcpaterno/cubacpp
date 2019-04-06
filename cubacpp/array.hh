#ifndef CUBACPP_ARRAY_HH
#define CUBACPP_ARRAY_HH

#include "Eigen/Dense"

namespace cubacpp {
  template <std::size_t N>
  using array = Eigen::Array<double, N, 1>;
}

#endif
