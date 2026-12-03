#!/usr/bin/env bash

# Configuration
COOKIE_FILE="cookie.txt"

if [ -z "$1" ]; then
    echo "Error: No day provided"
    echo "Usage: ./get_input.sh <day>"
    echo "Example: ./get_input.sh 1"
    exit 1
fi

URL="https://adventofcode.com/2026/day/$1/input"

if [[ "$URL" =~ /day/([0-9]+) ]]; then
    DAY=$1
    DIR_NAME="day${DAY}"

    if [ ! -d "$DIR_NAME" ]; then
        echo "Creating directory for Day $DAY..."
        mkdir "$DIR_NAME"
        cd "$DIR_NAME"
        touch solution.c
        cd ..
    fi
    
    OUTPUT_FILE="$DIR_NAME/input.txt"
else
    echo "Warning: invalid day number."
    echo "Saving to current directory."
    OUTPUT_FILE="input.txt"
fi

if [ ! -f "$COOKIE_FILE" ]; then
    echo "Error: Cookie file '$COOKIE_FILE' not found."
    exit 1
fi

echo "Downloading input to: $OUTPUT_FILE"
curl --cookie "$COOKIE_FILE" "$URL" -L -o "$OUTPUT_FILE"

if [ $? -eq 0 ]; then
    echo "Success! Saved to '$OUTPUT_FILE'."
else
    echo "Error: Download failed."
fi

