#!/usr/bin/env bash

set -e

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [ $# -lt 1 ]; then
    echo "用法: $0 {server|client|all}"
    exit 1
fi

MODE="$1"

"${ROOT_DIR}/build.sh" release

BUILD_DIR="${ROOT_DIR}/build"

case "${MODE}" in
    server)
        "${BUILD_DIR}/http_server"
        ;;
    client)
        "${BUILD_DIR}/http_client"
        ;;
    all)
        "${BUILD_DIR}/http_server" &
        SERVER_PID=$!
        sleep 1
        "${BUILD_DIR}/http_client"
        kill "${SERVER_PID}" || true
        ;;
    *)
        echo "未知模式: ${MODE}"
        exit 1
        ;;
esac

