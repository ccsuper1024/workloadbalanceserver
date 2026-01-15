#!/usr/bin/env bash

set -e

BUILD_TYPE="Debug"

if [ $# -ge 1 ]; then
    case "$1" in
        debug|Debug)
            BUILD_TYPE="Debug"
            ;;
        release|Release)
            BUILD_TYPE="Release"
            ;;
        *)
            echo "未知构建类型: $1"
            exit 1
            ;;
    esac
fi

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${ROOT_DIR}/build"

mkdir -p "${BUILD_DIR}"
cd "${BUILD_DIR}"

cmake -DCMAKE_BUILD_TYPE=${BUILD_TYPE} ..
cmake --build . -j"$(nproc)"

