#pragma once
#include <arduinoFFT.h>
#include <math.h>
#include <stdint.h>

// The pinned arduinoFFT 1.6.2 'Hann' uses 0.54*(1-cos), not 0.5.
// Its unscaled real-sine bin magnitude is peak * window sum / 2.
inline double bandLevel(arduinoFFT& fft, double* real, double* imag,
                        uint16_t lo, uint16_t hi) {
  fft.DCRemoval(real, 128);
  fft.Windowing(real, 128, FFT_WIN_TYP_HANN, FFT_FORWARD);
  fft.Compute(real, imag, 128, FFT_FORWARD);
  fft.ComplexToMagnitude(real, imag, 128);
  double power = 0;
  for (uint16_t bin = lo; bin <= hi; ++bin) power += real[bin] * real[bin];
  const double fullScale = 512.0 * 0.54 * 127.0 / 2.0;
  double level = sqrt(power / (hi - lo + 1)) / fullScale;
  return level < 1.0 ? level : 1.0;
}

struct Envelope {
  double level = 0;
  double update(double input, double elapsedSeconds) {
    const double tau = input > level ? 0.08 : 0.18;
    const double alpha = 1.0 - exp(-elapsedSeconds / tau);
    level += alpha * (input - level);
    return level;
  }
};
