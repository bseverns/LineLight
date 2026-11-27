// Native deterministic test of the same FFT and envelope used by the AVR build.
#include <cassert>
#include <cmath>
#include <arduinoFFT.h>
#include "dsp.h"

static double tone(unsigned n, unsigned bin, double amplitude) {
  return amplitude * sin(2.0 * 3.141592653589793 * bin * n / 128.0);
}

static double frame(unsigned bin, double amplitude, unsigned lo, unsigned hi) {
  double real[128], imag[128] = {};
  for (unsigned n = 0; n < 128; ++n) {
    const double sample = tone(n, bin, amplitude);
    real[n] = sample < -512 ? -512 : (sample > 511 ? 511 : sample); // ADC rails
  }
  arduinoFFT fft;
  return bandLevel(fft, real, imag, lo, hi);
}

int main() {
  const double in = frame(8, 200, 7, 9);
  const double out = frame(8, 200, 20, 22);
  assert(in > 0.1 && in <= 1.0);
  const double nearFull = frame(8, 500, 8, 8);
  assert(nearFull > 0.9 && nearFull < 0.99); // reject both under-scaling and early clamp
  assert(out < in * 0.01);                          // frequency selection
  assert(frame(8, 40, 7, 9) < in * 0.3);           // input dynamics survive
  assert(std::isfinite(frame(8, 2000, 7, 9)));
  assert(frame(8, 2000, 7, 9) <= 1.0);            // ADC clipping is bounded
  assert(frame(8, 0, 7, 9) == 0.0);               // silence is dark
  double dcReal[128], dcImag[128] = {};
  for (double& sample : dcReal) sample = 20.0;   // bias drift on silent input
  arduinoFFT dcFft;
  assert(bandLevel(dcFft, dcReal, dcImag, 1, 2) < 0.001);
  Envelope env;
  double bright = env.update(in, 0.02);
  for (int i = 0; i < 50; ++i) bright = env.update(in, 0.02);
  assert(bright > 0.1);
  for (int i = 0; i < 50; ++i) bright = env.update(0, 0.02);
  assert(bright < 0.002);                         // silence recovery
  Envelope fast, slow;
  for (int i = 0; i < 50; ++i) fast.update(in, 0.02);
  for (int i = 0; i < 100; ++i) slow.update(in, 0.01);
  assert(std::abs(fast.level - slow.level) < 0.00001); // wall-clock smoothing
}
