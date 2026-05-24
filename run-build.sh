#!/bin/bash
# Run the locally built CellWriter with maximum logging

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_BINARY="$SCRIPT_DIR/cellwriter"
LOG_FILE="$SCRIPT_DIR/cellwriter-debug.log"

if [ ! -f "$BUILD_BINARY" ]; then
    echo "Error: Built binary not found at $BUILD_BINARY"
    echo "Run 'make' to build the project first."
    exit 1
fi

if [ ! -x "$BUILD_BINARY" ]; then
    echo "Error: $BUILD_BINARY is not executable"
    exit 1
fi

echo "=========================================="
echo "Running locally built CellWriter (DEBUG MODE)"
echo "=========================================="
echo "Binary: $BUILD_BINARY"
echo "Log file: $LOG_FILE"
echo "All output will be logged to the file above"
echo "=========================================="
echo ""

# Run with both stderr and stdout captured to log file and displayed to console
"$BUILD_BINARY" "$@" 2>&1 | tee "$LOG_FILE"

echo ""
echo "=========================================="
echo "CellWriter terminated"
echo "Debug logs saved to: $LOG_FILE"
echo "=========================================="

