#include <cstdlib>
#include <iostream>

#include "sigen.hpp"
double SAMPLE_RATE_HZ = 1000.0;
double DURATION_S = 1.0;
double AMPLITUDE = 1.0;
double FREQUENCY_HZ = 10.0;
double INITIAL_PHASE_DEG = 0.0;
double DUTY_PERCENT = 50.0;
double DAMPING_COEFF = 2.0;
int main() {
  Signal sig(SAMPLE_RATE_HZ, DURATION_S);
  sig.cExponential(AMPLITUDE, FREQUENCY_HZ, INITIAL_PHASE_DEG, DAMPING_COEFF);
  sig.toCSV("../out.csv");
  std::system("cd .. && uv run sigplot.py out.csv");
  return 0;
}