# Calibration — after electrical qualification only

The current firmware has no serial band readout or AGC. Its low-edge pot selects bins 1..62 and its high-edge pot extends to at least the next bin, up to bin 63 (nominal spacing ~75 Hz). The former 50–120 Hz example cannot be selected exactly. Gain and analog input range are not calibrated by software; do not infer safe headroom from lamp brightness.

First pass the electrical gate in [stage readiness](STAGE_READINESS.md), including through continuity and ADC bias/headroom. Then feed calibrated tones at known levels, sweep the two pots, record actual bin boundaries, light duty and response time, and compare with the synthetic tests. Select material with quiet and loud passages for expressive assessment. If the lamp pegs or remains dark, measure the front-end and input level before changing firmware scaling; retain a physical calibration path without adding hidden controls or mandatory host software.
