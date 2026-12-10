#!/bin/bash

SOURCE="\${1:-demo}"
OUTPUT="\${2:-output}"

echo "🚀 Starting the pipeline..."
echo "   Source: \$SOURCE"
echo "   Output : \$OUTPUT/"

# Create output folders if needed
mkdir -p \$OUTPUT/frames
mkdir -p data

docker run --rm \
  -v "$(pwd):/app" \
  -v "$(pwd)/data:/app/data" \
  -v "$(pwd)/\$OUTPUT:/app/\$OUTPUT" \
  -w /app \
  vision-inspection:v1 \
  ./build/inspection_pipeline "\$SOURCE" --headless --output "\$OUTPUT"
