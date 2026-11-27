# LineLight concept and current state

**One lamp, two band knobs, offline.** This is a frequency-selective translation of line audio into light. The AVR firmware builds and passes native synthetic DSP tests; the physical instrument and audio through are **not qualified**. The KiCad file is an unwired starter drawing, not a manufacturable circuit. See [stage-readiness dossier](STAGE_READINESS.md).

The proposed through path is direct passive stereo continuity, independent of software, power and the sensing branch. Only high-impedance, power-off-safe taps may feed the analog front end and ADC. This is a proposal, **not an existing electrical circuit**. The initial AVR implementation senses A0, selects bins using two pots on A1/A2 and drives a low-voltage lamp with D9 PWM. It uses a 128-point Hann FFT at nominal ~9.6 kHz, mean selected-bin energy scaled to ADC peak, a time-based attack/release envelope, and no AGC. This deliberately preserves input dynamics. No audio is recorded or networked by firmware.

Build/test: `bash firmware/tests/run.sh` from repository root. Do not infer physical audio quality, safe line-through or electromagnetic quietness from a passing build. The former 256-point and buffer-through diagrams, claims of verified input range, and BLE/multi-lamp roadmap were not release evidence.

Code in this repository is MIT-licensed; its pinned arduinoFFT dependency is GPL-3.0, so distribution obligations require review. The hardware license file currently states **intent** to use CERN-OHL-S v2.0 but contains only a placeholder; include the complete license before distributing hardware under it. The default scope is low-voltage LED loads only; mains control is not part of this release path.
