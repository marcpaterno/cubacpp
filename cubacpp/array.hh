#ifndef CUBACPP_ARRAY_HH
#define CUBACPP_ARRAY_HH

#include "Eigen/Dense"

namespace cubacpp {
  // We use std::size_t so that this template alias interacts well with sizeof,
  // etc. We use the static_cast because Eigen uses 'int' as the non-type
  // template parameter. Why, oh why?
  template <std::size_t N>
  using array = Eigen::Array<double, static_cast<int>(N), 1>;
}

#endif
