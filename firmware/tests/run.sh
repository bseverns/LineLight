#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
pio run -d firmware
pio run -d firmware -t size
lib=firmware/.pio/libdeps/sparkfun_promini16/arduinoFFT/src
binary=$(mktemp "${TMPDIR:-/tmp}/linelight-dsp.XXXXXX")
trap 'rm -f "$binary"' EXIT
c++ -std=c++11 -w -include cstdint -I firmware/src -I "$lib" firmware/tests/dsp.cpp "$lib/arduinoFFT.cpp" -o "$binary"
"$binary"
printf 'Native synthetic-signal DSP checks passed\n'
