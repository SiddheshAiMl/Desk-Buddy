#!/usr/bin/env bash
# Run every test that needs no board: host C++, rejected configurations, dashboard.
# Set CXX to choose the compiler. Several words work, for example CXX="zig c++".
set -uo pipefail
cd "$(dirname "$0")/.." || exit 1
read -ra cxx <<< "${CXX:-c++}"
flags=(-std=c++20 -Ifirmware/DeskBuddy -Itests/host)
if ! command -v "${cxx[0]}" > /dev/null; then
  echo "No C++ compiler: '${cxx[0]}'. Install one or set CXX." >&2
  exit 1
fi
if ! command -v node > /dev/null; then echo "Node.js is required." >&2; exit 1; fi
shopt -s nullglob
host=(tests/host/*.cpp)
invalid=(tests/host/invalid/*.h)
js=(tests/*.cjs)
if [ ${#host[@]} -eq 0 ] || [ ${#invalid[@]} -eq 0 ] || [ ${#js[@]} -eq 0 ]; then
  echo "Missing tests: ${#host[@]} host, ${#invalid[@]} invalid configurations, ${#js[@]} dashboard" >&2
  exit 1
fi
out=$(mktemp -d) || exit 1
trap 'rm -rf "${out:?}"' EXIT

run_host() {
  "${cxx[@]}" "${flags[@]}" -Wall -Wextra -Werror "$1" -o "$2" && "$2"
}
# An invalid configuration must fail to compile, and for the stated reason.
run_invalid() {
  local first expect log
  IFS= read -r first < "$1"
  first=${first%$'\r'}
  expect=${first#// expect: }
  if [ "$expect" = "$first" ] || [ -z "$expect" ]; then
    echo "First line must be '// expect: <text>'"
    return 1
  fi
  if log=$("${cxx[@]}" "${flags[@]}" -x c++ -c "$1" -o "$2" 2>&1); then
    echo "Compiled, but should be rejected with: $expect"
    return 1
  fi
  if ! grep -qF -- "$expect" <<< "$log"; then
    printf 'Rejected without the expected message: %s\n%s\n' "$expect" "$log"
    return 1
  fi
}

names=()
pids=()
limit=${TEST_JOBS:-4}
start() {  # start <function> <file>
  while [ "$(jobs -rp | wc -l)" -ge "$limit" ]; do sleep 0.1; done
  local id=${#names[@]}
  names+=("$2")
  "$1" "$2" "$out/$id.exe" > "$out/$id.log" 2>&1 &
  pids+=($!)
}
for file in "${host[@]}"; do start run_host "$file"; done
for file in "${invalid[@]}"; do start run_invalid "$file"; done
failed=0
for id in "${!pids[@]}"; do
  if wait "${pids[$id]}"; then
    echo "ok   ${names[$id]}"
  else
    echo "FAIL ${names[$id]}"
    cat "$out/$id.log"
    failed=1
  fi
done
node --test "${js[@]}" || failed=1
if [ "$failed" -eq 0 ]; then
  echo "Passed: ${#host[@]} host, ${#invalid[@]} rejected configurations, ${#js[@]} dashboard files"
fi
exit "$failed"
