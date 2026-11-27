# Assumption ledger — not a qualification record

| Claim | Status / evidence needed |
|---|---|
| 5 V / 16 MHz ATmega328P Pro Mini, 128 samples, nominal 104 µs spacing, ~75 Hz bins | Source and linker build verified in `firmware/src/main.cpp`; sample cadence/jitter and bin accuracy **not measured**. The former 256-point/37.5 Hz claim was incorrect. |
| −20 to +4 dBu line input | Proposed operating range only. No recorded sweep, noise floor, or clipping measurement; the prior “verified” assertion is withdrawn. |
| 12 V lamp and 5 V analog/MCU rail | Candidate low-voltage architecture. Supply and ground topology not wired in the KiCad file. |
| Two linear pots on A1/A2 and audio on A0; D9 PWM | Firmware pins only; schematic has no validated Pro Mini mapping. |
| PWM ~31 kHz and no audible leakage | Timer1 configuration is compiled; actual frequency, audio leakage and ground behavior need bench tests. |
| Stereo line-through under power loss | **Release-blocking requirement, not present in the existing schematic or build guide.** Passive continuity and powered/unpowered loading must be measured. |
| FFT light behavior | Native deterministic synthetic tests pass; analog, LED and live musical response remain unverified. |
