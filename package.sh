#!/usr/bin/env bash

set -e

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

"${ROOT_DIR}/build.sh" release

BUILD_DIR="${ROOT_DIR}/build"
DIST_DIR="${ROOT_DIR}/dist"
PKG_DIR="${DIST_DIR}/http_lb_server_client"

mkdir -p "${PKG_DIR}"

cp "${BUILD_DIR}/http_server" "${PKG_DIR}/"
cp "${BUILD_DIR}/http_client" "${PKG_DIR}/"
cp "${ROOT_DIR}/deploy.sh" "${PKG_DIR}/"
cp "${ROOT_DIR}/build.sh" "${PKG_DIR}/"
cp "${ROOT_DIR}/test.sh" "${PKG_DIR}/"
cp "${ROOT_DIR}/http_load_balancer_requirements.md" "${PKG_DIR}/"

cd "${DIST_DIR}"
tar czf http_lb_server_client.tar.gz http_lb_server_client
echo "打包完成: ${DIST_DIR}/http_lb_server_client.tar.gz"

