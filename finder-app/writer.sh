#!/bin/bash

writefile=$1
writestr=$2

if [ $# -ne 2 ] || [ -z "$writefile" ] || [ -z "$writestr" ]; then
    echo "Usage: $0 <writefile> <writestr>"
    exit 1
fi

mkdir -p "$(dirname "$writefile")"

if ! echo "$writestr" > "$writefile"; then
    echo "Error: cannot create $writefile"
    exit 1
fi
