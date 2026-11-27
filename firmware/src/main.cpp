// LineLight-1 AVR baseline: line audio is sensed only; it never routes through the MCU.
#include <Arduino.h>
#include <arduinoFFT.h>
#include "dsp.h"

static const uint8_t PIN_AUDIO = A0, PIN_LOW = A1, PIN_HIGH = A2, PIN_PWM = 9;
static const uint16_t N = 128;
static const uint32_t SAMPLE_PERIOD_US = 104; // nominal 9615 Hz; measure on device
static arduinoFFT fft;
static double real[N], imag[N];
static Envelope envelope;
static uint32_t lastFrameUs;

static void sample() {
  uint32_t next = micros();
  for (uint16_t i = 0; i < N; ++i) {
    while (static_cast<int32_t>(micros() - next) < 0) {}
    next += SAMPLE_PERIOD_US;
    real[i] = analogRead(PIN_AUDIO) - 512.0;
    imag[i] = 0;
  }
}

void setup() {
  pinMode(PIN_PWM, OUTPUT);
  digitalWrite(PIN_PWM, LOW);
  analogReference(DEFAULT);
  // ADC prescaler 64: ~52 us conversion at 16 MHz, below the 104 us slot.
  // ponytail: polling remains; scope sampling jitter before claiming spectral accuracy.
  ADCSRA = (ADCSRA & ~(_BV(ADPS0) | _BV(ADPS1) | _BV(ADPS2))) | _BV(ADPS2) | _BV(ADPS1);
  TCCR1A = _BV(WGM10) | _BV(COM1A1); // phase-correct 8-bit, OC1A non-inverting
  TCCR1B = _BV(CS10);                 // 16 MHz / 510 ~= 31.37 kHz
  OCR1A = 0;
  lastFrameUs = micros();
}

void loop() {
  sample();
  const uint16_t low = analogRead(PIN_LOW);
  const uint16_t high = analogRead(PIN_HIGH);
  const uint16_t lo = 1 + static_cast<uint32_t>(low) * 61 / 1023; // 1..62
  const uint16_t hi = lo + 1 + static_cast<uint32_t>(high) * (62 - lo) / 1023; // <=63
  const double input = bandLevel(fft, real, imag, lo, hi);
  const uint32_t now = micros();
  const double level = envelope.update(input, (now - lastFrameUs) / 1000000.0);
  lastFrameUs = now;
  const double duty = level * level * 255.0; // gamma 2; no normalization to track loudness
  OCR1A = static_cast<uint8_t>(duty > 255.0 ? 255 : duty + 0.5);
}
