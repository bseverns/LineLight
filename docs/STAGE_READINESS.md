# Stage-readiness dossier — design proposal, not electrical sign-off

## Verified baseline and blockers

At the present revision, `bash firmware/tests/run.sh` compiles the pinned AVR firmware and executes native synthetic-signal checks. Its static RAM report is not stack measurement. The checked-in KiCad file has 26 placed symbols and 12 labels but **zero wires, junctions, no-connects or embedded library symbols**. `hardware/README.txt` explicitly instructs the builder to finish wiring. Therefore neither the BOM nor the prose is a validated netlist; **do not insert this hardware into a live audio chain**.

| Risk | Direct evidence | Required resolution |
|---|---|---|
| Audio path interruption, stereo collapse | `hardware/LineLight-1.kicad_sch` J1/J2 unwired; `docs/build-guide.md` previously sent L/R to a mono sum then a single buffer/OUT tip | Hardwire independent L/R through; verify unpowered continuity and isolation before any stage use. |
| MCU and op-amp identity | Schematic U1 LM358 and J3/J4 ProMicro connectors; BOM U1 Pro Mini, U2 MCP6002; AVR source A0/A1/A2/D9 | Redraw with exact Pro Mini pins, supply and FTDI header; reconcile refs and footprint/pin mapping. Do not silently substitute. |
| Analog input undefined | Unwired R1–R6, C1/C2, D1/D2, U1 and ADC_A0 | Review pin-level coupling, midpoint, filter, clamps and op-amp rails; run ERC and bench tests. |
| Supply and driver undefined | Unwired J5/J6, Q1, D3 and power labels; BOM buck MOD1 absent | Add exact protected 12→5 V path, lamp return, gate pulldown, connector polarity and load ratings. |
| Aliasing and acquisition | Earlier proposal 10 kΩ + 1 nF has ideal corner ~15.9 kHz, above ~4.8 kHz Nyquist; firmware nominal 104 µs slots | Design measured low-pass and ADC settling for A0 after pot reads; scope real sampling jitter. |
| Input headroom and power-off | Earlier 100 kΩ divider is a high-impedance midpoint; old guide placed ground-referenced buffer before coupling; clamps may back-feed unpowered VCC | Select actual gain, bias impedance and op-amp common-mode range; prove line range, fault current and power-off non-loading. |
| Claims and licensing | Former ledger claimed verified input range without measurements; pinned arduinoFFT is GPL-3.0 | Record measured ranges, comply with upstream license before distribution. |

## Proposed independent signal flow (not a wired schematic)

```text
J1 tip   ================================ J2 tip   (left, passive)
J1 ring  ================================ J2 ring  (right, passive)
J1 sleeve =============================== J2 sleeve (shared reference, grounding to be reviewed)
    |L high-Z current-limited sense    |R high-Z current-limited sense
    +------------- measurement-only sum +
                   AC coupling -> bounded VCC/2 bias -> buffered low-pass
                   -> fault-current-limited A0 -> FFT -> two pots -> D9 -> low-voltage lamp
```

No MCU, buck, powered buffer, FET, transformer or software switch belongs in series with either through conductor. Use power-off isolation on sense branches so inputs cannot back-power rails or load the through line. A normally-closed stereo relay is only justified if passive uninterrupted wiring cannot meet an explicitly measured requirement. A passive through path is not by itself proof of grounding safety or channel isolation; test with intended connectors, source and load. Balanced TRS service requires a separate design; this proposal assumes unbalanced stereo TRS, not balanced mono TRS.

## Target decision — AVR retained, Pico exploratory

Keep the original 5 V Pro Mini AVR target as the reference. A **non-wireless Raspberry Pi Pico** could support the same offline two-pot/one-lamp instrument with more RAM and compute and three exposed ADC inputs, but it is **not pin-, voltage- or timer-compatible**: 3.3 V GPIO/ADC, different reference/bias/clamps, pot rail, PWM, boot/service power and gate-drive qualification are needed. The AVR-specific Timer1 registers, ADC midpoint 512 and A0–A2 mapping cannot simply be recompiled. Do not add a Pico release build or new UI until a physical requirement exceeds the AVR baseline; preserve the AVR environment. Any Pico prototype must first reproduce the same host DSP invariants, then separately measure sampling, PWM and analog/power performance on its own board.

## Release gates (independent evidence, all required)

1. **Software:** Pinned clean build and CI, reported flash/static SRAM, deterministic selectivity, level scaling, silence recovery and clipping checks; static SRAM plus measured worst-case stack margin; real-target ADC cadence/jitter and frame/PWM timing recorded. CI success alone does not pass the latter measurements.
2. **Electrical:** Complete connected schematic and ERC with pin/net review, exact BOM and protected supply. Bench-test L/R continuity, insertion loss, channel isolation and source loading with power on/off, boot/reset, firmware hang, hot-plug and lamp transients; any unexpected interruption/degradation blocks release. Measure bias/headroom from −20 to +4 dBu candidate range, clipping, anti-alias attenuation, ADC settling, hum, PWM leakage, current and thermal rise. Record setup, instruments, source/load, measured values and limits **before** declaring a pass.
3. **Physical performance:** Assembled prototype and enclosure with strain relief, low-voltage isolation, connector labeling and service access; verify stage-duration audio continuity and perceptible musical band response across representative material, venue grounding and lighting loads. Repeat on final PCB/firmware revision and archive per-unit checks. No software simulation substitutes for this gate.

## Incremental roadmap

A. **Now:** freeze this AVR software baseline; no stage use. B. **Next:** design passive stereo through and isolated sense branch, complete schematic/BOM/PCB; run ERC and independent design review. C. **Then:** bench electrical gate with fault/power-cycle tests and adjust analog/calibration values from measurements. D. **Finally:** assemble, perform physical stage-duration gate and issue a revision-bound release record. Pico remains a separate comparison prototype only if AVR measured timing or control resolution is inadequate. Multi-lamp, BLE, MIDI and mandatory host software are out of scope.
