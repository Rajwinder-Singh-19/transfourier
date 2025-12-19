#pragma once
#include <complex>
#include <string>
#include <vector>
class Signal {
 private:
  double sample_rate_Hz;
  double duration_s;
  size_t num_samples;
  std::vector<std::complex<double>> value;

 public:
  Signal(double sample_rate_Hz, double duration_s);
  void rSinusoid(double amplitude, double frequency_Hz,
                 double initial_phase_deg, double damping_coeff);
  void rSawtooth(double amplitude, double frequency_Hz,
                 double initial_phase_deg, double damping_coeff);
  void rSquare(double amplitude, double frequency_Hz, double initial_phase_deg,
               double duty_percent, double damping_coeff);
  void rTriangle(double amplitude, double frequency_Hz,
                 double initial_phase_deg, double duty_percent,
                 double damping_coeff);

  void cExponential(double amplitude, double frequency_Hz,
                    double initial_phase_deg, double damping_coeff);

  void toCSV(const std::string& file_path);

 private:
  static void wrap_phase(double& phase);
  double sample_time(size_t n);
};
