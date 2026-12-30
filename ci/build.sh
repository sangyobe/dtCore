#!/usr/bin/env bash
set -euo pipefail

echo "=== Build Environment ==="

if [[ -n "${ARTF_INSTALL_DIR:-}" && -f "${ARTF_INSTALL_DIR}/versions.txt" ]]; then
    cat "${ARTF_INSTALL_DIR}/versions.txt"
else
    echo "INFO: ${ARTF_INSTALL_DIR:-ARTF_INSTALL_DIR}/versions.txt 없음 - 계속 진행"
fi

echo "========================="

cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DBUILD_UNIT_TESTS=OFF \
    -DBUILD_dtProto=ON \
    -DBUILD_dtProto_gRPC=ON \
    -DBUILD_dtCore_EtherCAT=ON \
    -DBUILD_EXAMPLES=ON \
    -DBUILD_EXAMPLES_eCAL=ON \
    -DBUILD_EXAMPLES_gRPC=ON \
    -DBUILD_EXAMPLES_MCAP=ON

# 라이브러리는 엄격하게 빌드한다: 실패하면 job을 실패 처리한다.
# (과거에는 전체 빌드에 '|| true'가 붙어 있어 라이브러리 컴파일 오류도 통과했다.)
LIB_TARGETS=(dtcore dtcore_grpc dtcore_ethercat dtproto dtproto_grpc)
cmake --build build -j"$(nproc)" --target "${LIB_TARGETS[@]}"

# examples 는 실패를 허용하되 결과를 로그에 남긴다.
if cmake --build build -j"$(nproc)"; then
    echo "=== Examples build: OK ==="
else
    echo "WARNING: examples 빌드 실패 (허용됨) - 위 로그를 확인하세요."
fi

echo "=== Build complete ==="
