#!/bin/sh
set -eu

unity_dir=${1:?Uso: sh run_strategy_tests.sh /caminho/Unity}
script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
firmware_dir=$(CDPATH= cd -- "$script_dir/../.." && pwd)
build_dir="$firmware_dir/test_app/build/host"
mkdir -p "$build_dir"

# Compila os mesmos fontes e testes Unity usados no ESP-IDF.
# As exceções de warnings são do esqueleto dos comportamentos ainda pendentes.
"${CC:-cc}" -std=c11 -Wall -Wextra -Werror \
    -Wno-unused-parameter -Wno-unused-function -Wno-unused-const-variable \
    -I"$unity_dir/src" -I"$script_dir/include" \
    -I"$firmware_dir/components/application/include" \
    -I"$firmware_dir/components/interfaces/include" \
    -I"$firmware_dir/components/infrastructure/events/include" \
    "$unity_dir/src/unity.c" "$script_dir/test_main.c" \
    "$firmware_dir/test_app/main/test_strategy.c" \
    "$firmware_dir/test_app/main/test_search.c" \
    "$firmware_dir/test_app/main/test_speed_ramp.c" \
    "$firmware_dir/components/application/strategy.c" \
    "$firmware_dir/components/application/speed_ramp.c" \
    -o "$build_dir/strategy_tests"

"$build_dir/strategy_tests"
