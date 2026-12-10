#!/bin/bash
set -e

echo "🐳 Build Docker image..."
docker build -t vision-inspection:v1 .

echo "🔨 Compiling inside the container..."
docker run --rm -v "$(pwd):/app" -w /app vision-inspection:v1 bash -c \
    "mkdir -p build && cd build && cmake .. && make -j\$(nproc)"

echo "✅ Build complete. Executable: ./build/inspection_pipeline"
