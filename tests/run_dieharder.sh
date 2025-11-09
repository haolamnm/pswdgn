#!/bin/bash
#
# Runs the 'dieharder' test suite on the pswdgn output.
# This test can take a very long time.
#
# Usage: ./run_dieharder.sh /path/to/pswdgn
#

set -e

EXECUTABLE=$1

if [ -z "$EXECUTABLE" ]; then
    echo "Usage: $0 /path/to/pswdgn"
    exit 1
fi

if ! command -v dieharder &> /dev/null; then
    echo "Error: 'dieharder' is not installed."
    echo "Please install it (e.g., 'sudo apt install dieharder') to run this test."
    exit 1
fi

echo "-- Generating 100MB of test data (this may take a moment)..."
# Generate ~100MB of data
# 100MB / 64 chars per line = 1,562,500 lines
# Each line is 64 chars + 1 newline = 65 bytes
# Let's generate 1.6 million lines of length 64
# Total data = 1,600,000 * 64 = 102,400,000 bytes
COUNT=1600000
LENGTH=64

$EXECUTABLE --length=$LENGTH | head -n $COUNT | tr -d '\n' > test_data.bin

echo "-- Running dieharder on test_data.bin (this will take a long time)..."
# Run dieharder on the raw binary data
dieharder -a -g 200 -f test_data.bin

echo "-- The dieharder test complete."
rm test_data.bin
