#!/bin/bash

SOURCE="submissions"
BACKUP="backup"
REPORT="report.txt"
ERRORS="errors.log"

mkdir -p "$BACKUP"

processed=0
duplicates=0
backed_up=0

declare -A hashes

for file in "$SOURCE"/*; do
    if [[ -f "$file" ]]; then
        ((processed++))

        hash=$(md5sum "$file" 2>>"$ERRORS" | awk '{print $1}')

        if [[ -n "${hashes[$hash]}" ]]; then
            ((duplicates++))
            echo "Duplicate: $file" >> "$REPORT"
        else
            hashes[$hash]=1
            cp "$file" "$BACKUP"/ 2>>"$ERRORS"
            ((backed_up++))
        fi
    fi
done

echo "Files Processed: $processed" >> "$REPORT"
echo "Duplicates Found: $duplicates" >> "$REPORT"
echo "Files Backed Up: $backed_up" >> "$REPORT"