#!/bin/bash
#
# Runs the 'ent' test suite for basic entropy analysis.
#
# Usage: ./run_ent.sh /path/to/pswdgn
#

set -e

EXECUTABLE=$1

if [ -z "$EXECUTABLE" ]; then
    echo "Usage: $0 /path/to/pswdgn"
    exit 1
fi

if ! command -v ent &> /dev/null; then
    echo "Error: 'ent' is not installed."
    echo "Please install it (e.g., 'sudo apt install ent') to run this test."
    exit 1
fi

echo "-- Generating 1MB of test data for 'ent'..."
# Generate ~1MB of data (1,048,576 bytes)
# 1MB / 64 chars = 16384 lines
COUNT=16384
LENGTH=64

$EXECUTABLE --length=$LENGTH | head -n $COUNT | tr -d '\n' > test_data.bin

echo "-- Running 'ent' on test_data.bin"
ent test_data.bin

echo "-- The 'ent' test complete."
echo "Look for:"
echo "1. Entropy: Should be close to 6.0 bits per byte (log2(62) if no symbols) or higher."
echo "2. Chi Square: Should be in the 10% - 90% range."
echo "3. Mean: Should be around 78 (avg ASCII value of all chars)."
echo "4. Monte Carlo (Pi): Should be close to 3.14159."
echo "5. Serial Correlation: Should be close to 0.0."

rm test_data.bin
