#!/usr/bin/env bash
set -e

# Build C++ binary and run tests first
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure

mkdir -p data
OUT_FILE="data/phy_sweep.jsonl"
> "$OUT_FILE"

echo "Running SNR sweep..."

# TODO 13: Write nested `for` loops in Bash:
# - Outer loop: MOD in QPSK 16QAM
# - Inner loop: SNR from -2 to 24 (step 1) using `seq -2 1 24`
# - Inside the loop, run:
#     ./build/phy_sim --snr "$SNR" --mod "$MOD" --blocks 1000 --max-harq 4 >> "$OUT_FILE"

echo "Sweep complete! Saved to $OUT_FILE"
