#!/bin/bash
# Run the installed system version of CellWriter

which cellwriter > /dev/null 2>&1
if [ $? -ne 0 ]; then
    echo "Error: cellwriter not found in PATH. Is it installed?"
    exit 1
fi

echo "Running installed CellWriter from system..."
cellwriter "$@"
