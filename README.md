# LineLight — a listening lamp in development

LineLight translates a physically selected frequency band of line-level audio into one low-voltage lamp. It is intended to be a standalone, offline instrument with two band knobs. **It is not yet safe to insert into a performance audio chain.** The checked-in KiCad drawing is unwired and its earlier build guide describes a mono buffer in the through path; neither establishes fail-safe stereo through.

- [Stage-readiness dossier](docs/STAGE_READINESS.md): discrepancy/risk register, passive-through proposal, AVR/Pico decision, electrical and physical release gates.
- [AVR firmware](firmware/README.md): pinned PlatformIO build and synthetic DSP tests (`bash firmware/tests/run.sh` from repository root).
- [Build guide](docs/build-guide.md): design hold points, not assembly instructions for stage use.
- [Assumption ledger](docs/ASSUMPTION_LEDGER.md): what is known and what still needs measurement.

The software build is not a qualified device. Keep live audio out of this prototype until the audio-through and power-off gates pass on a complete schematic and assembled hardware.
