#ifndef CUBACPP_INTEGRATION_RESULT_HH
#define CUBACPP_INTEGRATION_RESULT_HH

#include <ostream>
#include <vector>

namespace cubacpp {

  // All integration functions in cubacpp return an object of one of two types.
  // When integrating a function that has a fixed-size return value (e.g.
  // 'double' or 'std::arary<double, 3>', the type integration_results<N> is
  // used. When integrating a function that has a return type of std::vector<T>,
  // the type integration_results_v is used.

  // integration_results_v is used for returning integration results
  // for integrands that return std::vector.

  struct integration_results_v {
    std::vector<double> value;
    std::vector<double> error;
    std::vector<double> prob;
    long long neval;
    int nregions;
    int status;

    bool
    converged() const
    {
      return status == 0;
    };
  };

  std::ostream&
  operator<<(std::ostream& os, integration_results_v const& r)
  {
    os << "neval: " << r.neval << " nregions:" << r.nregions
       << " status:" << r.status << '\n';
    for (std::size_t i = 0; i != r.value.size(); ++i) {
      os << "Value:" << r.value[i] << " +/- " << r.error[i]
         << " prob: " << r.prob[i] << '\n';
    }
    return os;
  }
  // All integration functions in cubacpp return an object of type
  // integration_result. This object contains the output of the
  // underlying CUBA integration routine called.
  template <std::size_t N>
  struct integration_results {
    std::array<double, N> value;
    std::array<double, N> error;
    std::array<double, N> prob;
    long long neval;
    int nregions;
    int status;

    bool
    converged() const
    {
      return status == 0;
    };
  };

  template <>
  struct integration_results<1> {
    double value;    // the best estimate of the integral
    double error;    // the estimated uncertainty of the integral
    double prob;     // the chisquared probability; see CUBA docs
    long long neval; // the number of integrand evalutions used
    int nregions;    // the number of regions used for evaluation, -1 for VEGAS
    int status;      // 0 indicates convergence, anything else failure

    bool
    converged() const
    {
      return status == 0;
    };
  };

  using integration_result = integration_results<1>;

  template <std::size_t N>
  std::ostream&
  operator<<(std::ostream& os, integration_results<N> const& r)
  {
    os << "neval: " << r.neval << " nregions: " << r.nregions
       << " status: " << r.status << '\n';
    for (std::size_t i = 0; i != N; ++i) {
      os << "Value: " << r.value[i] << " +/- " << r.error[i]
         << " prob: " << r.prob[i] << '\n';
    }
    return os;
  }

  std::ostream&
  operator<<(std::ostream& os, integration_result const& r)
  {
    os << "neval: " << r.neval << " nregions: " << r.nregions
       << " status: " << r.status << '\n'
       << "Value: " << r.value << " +/- " << r.error << " prob: " << r.prob;

    return os;
  }
}

#endif
