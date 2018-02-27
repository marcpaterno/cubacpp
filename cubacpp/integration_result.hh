#ifndef CUBACPP_INTEGRATION_RESULT_HH
#define CUBACPP_INTEGRATION_RESULT_HH

#include <ostream>

namespace cubacpp {

  // All integration functions in cubacpp return an object of type
  // integration_result. This object contains the output of the
  // underlying CUBA integration routine called.

  struct integration_result {
    double value;    // the best estimate of the integral
    double error;    // the estimated uncertainty of the integral
    double prob;     // the chisquared probability; see CUBA docs
    long long neval; // the number of integrand evalutions used
    int status;      // 0 indicates convergence, anything else failure

    bool
    converged() const
    {
      return status == 0;
    };
  };

  std::ostream&
  operator<<(std::ostream& os, integration_result const& r)
  {
    os << "Value: " << r.value << " +/- " << r.error << " prob: " << r.prob
       << " neval: " << r.neval << " status: " << r.status;
    return os;
  }
}

#endif
