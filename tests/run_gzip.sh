#!/bin/bash
#
# Runs a simple compression test using 'gzip'.
# Highly random data should be incompressible.
#
# Usage: ./tests/run_gzip.sh /path/to/pswdgn
#

set -e

EXECUTABLE=$1

if [ -z "$EXECUTABLE" ]; then
    echo "Usage: $0 /path/to/pswdgn"
    exit 1
fi

echo "-- Generating 1MB of test data for 'gzip'..."
# Generate ~1MB of data (1,048,576 bytes)
COUNT=16384
LENGTH=64

$EXECUTABLE --length=$LENGTH | head -n $COUNT | tr -d '\n' > test_data.bin

echo "-- Running 'gzip' compression test..."
ORIG_SIZE=$(stat -c%s "test_data.bin")
gzip -f -k test_data.bin
GZIP_SIZE=$(stat -c%s "test_data.bin.gz")

COMP_RATIO=$(awk "BEGIN {print $GZIP_SIZE / $ORIG_SIZE * 100}")

echo "Original size:   $ORIG_SIZE bytes"
echo "Compressed size: $GZIP_SIZE bytes"
echo "Compression ratio: $COMP_RATIO %"

if (( $(echo "$COMP_RATIO > 100" | bc -l) )); then
    echo "PASSED: Data is incompressible (compressed size > original size)."
else
    echo "WARNING: Data appears compressible. Check entropy."
fi

rm test_data.bin
rm test_data.bin.gz
