#include "sigen.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <numbers>

inline void Signal::wrap_phase(double& phase) {
  if (phase >= 1.0) {
    phase -= 1.0;
  } else if (phase < 0.0) {
    phase += 1.0;
  }
}

inline double Signal::sample_time(size_t n) {
  return static_cast<double>(n) / sample_rate_Hz;
}

Signal::Signal(double sample_rate_Hz, double duration_s)
    : sample_rate_Hz(sample_rate_Hz), duration_s(duration_s) {
  num_samples = static_cast<size_t>(std::ceil(sample_rate_Hz * duration_s));
  value.reserve(num_samples);
  for (size_t i = 0; i < num_samples; i++) {
    value.emplace_back(0.0, 0.0);
  }
}

void Signal::rSinusoid(double amplitude, double frequency_Hz,
                       double initial_phase_deg, double damping_coeff) {
  value.clear();
  value.resize(num_samples);
  double phase = initial_phase_deg / 360.0;
  double phase_inc = frequency_Hz / sample_rate_Hz;
  double alpha_t = -damping_coeff / sample_rate_Hz;
  for (size_t i = 0; i < num_samples; i++) {
    double mag = amplitude * std::exp(alpha_t * static_cast<double>(i));
    value[i] = {mag * std::sin(2.0 * std::numbers::pi * phase), 0.0};
    phase += phase_inc;
    wrap_phase(phase);
  }
}

void Signal::rSawtooth(double amplitude, double frequency_Hz,
                       double initial_phase_deg, double damping_coeff) {
  value.clear();
  value.resize(num_samples);
  double phase = initial_phase_deg / 360.0;
  double phase_inc = frequency_Hz / sample_rate_Hz;
  double alpha_t = -damping_coeff / sample_rate_Hz;
  for (size_t i = 0; i < num_samples; i++) {
    double mag = amplitude * std::exp(alpha_t * static_cast<double>(i));
    value[i] = {mag * (2.0 * phase - 1.0), 0.0};
    phase += phase_inc;
    wrap_phase(phase);
  }
}

void Signal::rSquare(double amplitude, double frequency_Hz,
                     double initial_phase_deg, double duty_percent,
                     double damping_coeff) {
  value.clear();
  value.resize(num_samples);
  double phase = initial_phase_deg / 360.0;
  double phase_inc = frequency_Hz / sample_rate_Hz;
  double duty_cycle = duty_percent / 100.0;
  duty_cycle = std::clamp(duty_cycle, 1e-8, 1.0 - 1e-8);
  double alpha_t = -damping_coeff / sample_rate_Hz;
  for (size_t i = 0; i < num_samples; i++) {
    double mag = amplitude * std::exp(alpha_t * static_cast<double>(i));
    phase < duty_cycle ? value[i] = {mag, 0.0} : value[i] = {-mag, 0.0};
    phase += phase_inc;
    wrap_phase(phase);
  }
}

void Signal::rTriangle(double amplitude, double frequency_Hz,
                       double initial_phase_deg, double duty_percent,
                       double damping_coeff) {
  value.clear();
  value.resize(num_samples);
  double phase = initial_phase_deg / 360.0;
  double phase_inc = frequency_Hz / sample_rate_Hz;
  double duty_cycle = duty_percent / 100.0;
  duty_cycle = std::clamp(duty_cycle, 1e-8, 1.0 - 1e-8);
  double alpha_t = -damping_coeff / sample_rate_Hz;
  for (size_t i = 0; i < num_samples; i++) {
    double mag = amplitude * std::exp(alpha_t * static_cast<double>(i));
    if (phase < duty_cycle) {
      value[i] = {mag * (2.0 * phase / duty_cycle - 1.0), 0.0};
    } else {
      value[i] = {mag * (1.0 - 2.0 * (phase - duty_cycle) / (1.0 - duty_cycle)),
                  0.0};
    }
    phase += phase_inc;
    wrap_phase(phase);
  }
}

void Signal::cExponential(double amplitude, double frequency_Hz,
                          double initial_phase_deg, double damping_coeff) {
  value.clear();
  value.resize(num_samples);
  double phase = initial_phase_deg / 360.0;
  double phase_inc = frequency_Hz / sample_rate_Hz;
  double alpha_t = -damping_coeff / sample_rate_Hz;
  for (size_t i = 0; i < num_samples; i++) {
    double mag = amplitude * std::exp(alpha_t * static_cast<double>(i));
    value[i] = std::polar(mag, 2.0 * std::numbers::pi * phase);
    phase += phase_inc;
    wrap_phase(phase);
  }
}

void Signal::toCSV(const std::string& file_path) {
  std::ofstream file(file_path);

  file.precision(10);
  if (!file.is_open()) {
    throw std::runtime_error("Could not open file for writing: " + file_path);
  }
  file << ", , , , , , ," << num_samples << " samples at " << sample_rate_Hz
       << " Hz over " << duration_s << " seconds\n\n";
  file << "n, Time (s), Real, Imaginary, Magnitude, Argument (rad)\n";
  for (size_t i = 0; i < num_samples; i++) {
    double time_s = static_cast<double>(i) / sample_rate_Hz;
    file << i << ", " << time_s << ", " << value[i].real() << ", "
         << value[i].imag() << ", " << std::abs(value[i]) << ", "
         << std::arg(value[i]) << "\n";
  }

  file.close();
}
