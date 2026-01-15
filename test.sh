#!/usr/bin/env bash

set -e

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${ROOT_DIR}/build"

if [ ! -d "${BUILD_DIR}" ]; then
    "${ROOT_DIR}/build.sh"
fi

cd "${BUILD_DIR}"

ctest --output-on-failure

