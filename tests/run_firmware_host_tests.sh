#!/usr/bin/env bash
set -euo pipefail
repo_root="$(cd "$(dirname "$0")/.." && pwd)"
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT
g++ -std=c++17 -Wall -Wextra -Werror \
  -I"$repo_root/tests/firmware_stubs" \
  "$repo_root/tests/test_firmware_host.cpp" \
  -o "$build_dir/test_firmware_host"
"$build_dir/test_firmware_host"
