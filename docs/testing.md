# Test plan (no physical passes recorded)

Software: run `bash firmware/tests/run.sh` in a clean checkout. It builds AVR firmware, reports static SRAM and flash, and runs synthetic sine/silence/clipping/time-response checks against the same DSP function and pinned FFT library as firmware. CI executes the same script. This does not measure stack, ADC cadence or light output.

Electrical and physical: use the distinct gates and required power-on/off, reset/hang, stereo-through, analog, anti-alias, PWM, thermal and stage-duration tests in [stage readiness](STAGE_READINESS.md). Set numeric acceptance limits, source/load conditions and measurement method in a revision-bound test record **before** recording a pass. Any unexpected interruption or degradation of the through audio is a release blocker, even if the lamp appears correct. No assembled-unit results are present in this repository.
