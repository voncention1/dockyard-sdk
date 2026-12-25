#!/bin/sh
cmake --build build
ASAN_OPTIONS=detect_leaks=1:halt_on_error=0:print_stats=1 ctest --test-dir build -C Debug --output-on-failure

# Old style
# ASAN_OPTIONS=detect_leaks=1:halt_on_error=0:print_stats=1 cmake --build build --target test
# status=$?
# if [ "$status" -ne 0 ]; then
#     if [ -t 1 ]; then
#         printf '\033[31m%s\033[0m\n' "Previous tests failed, running via ctest to get output..."
#     else
#         printf '%s\n' "Previous tests failed, running via ctest to get output..."
#     fi
#     sleep 2
#     clear
# fi