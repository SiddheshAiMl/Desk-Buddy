#!/usr/bin/env bash
# Compile the firmware for each hardware profile and enforce size budgets.
#
#   scripts/build-profiles.sh                       every profile, the sample and a build without Blynk
#   scripts/build-profiles.sh minimal headless      selected profiles
#   scripts/build-profiles.sh minimal+noblynk       the same profile with BUDDY_BLYNK 0
#   scripts/build-profiles.sh example               hardware_example.h as the local configuration
#
# Your secrets.h, ota_key.h and hardware_local.h are never read or copied.
# Environment: ARDUINO_CLI, BUDDY_BUILD_DIR, BUDDY_MAX_FLASH, BUDDY_MAX_RAM, BUDDY_JOBS.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
src=$root/firmware/DeskBuddy
cli=${ARDUINO_CLI:-arduino-cli}
fqbn=esp32:esp32:esp32c3:CDCOnBoot=cdc,PartitionScheme=min_spiffs
slot=1966080  # app partition in the Minimal SPIFFS layout
max_flash=${BUDDY_MAX_FLASH:-1671168}  # app image, 85% of the slot. 0.7 used 1560432
max_ram=${BUDDY_MAX_RAM:-57344}  # static RAM, 56 KiB. 0.7 used 52632
work=${BUDDY_BUILD_DIR:-${TMPDIR:-/tmp}/deskbuddy-profiles}

profiles=()
while IFS= read -r name; do profiles+=("$name"); done < <(
  sed -nE 's/^[[:space:]]*(inline )?constexpr (Hardware::)?Profile ([a-z0-9_]+).*/\3/p' "$src/profiles.h")
if [ ${#profiles[@]} -eq 0 ]; then echo "No profiles found in profiles.h" >&2; exit 1; fi
if [ $# -gt 0 ]; then targets=("$@"); else targets=("${profiles[@]}" example "${profiles[0]}+noblynk"); fi
for target in "${targets[@]}"; do
  name=${target%+noblynk}
  if [ "$name" != example ] && [[ " ${profiles[*]} " != *" $name "* ]]; then
    echo "Unknown profile '$name'. Choose from: ${profiles[*]} example" >&2
    exit 1
  fi
done

mkdir -p "$work"
# arduino-cli discards the build path when the sketch moves, so the stage stays in one place.
# Empty it first. No header may survive from an earlier run.
stage=$work/stage/DeskBuddy
mkdir -p "$stage"
find "${stage:?}" -maxdepth 1 -type f \( -name '*.h' -o -name '*.ino' \) -delete
for file in "$src"/*.h "$src"/*.ino; do
  case ${file##*/} in secrets.h|ota_key.h|hardware_local.h) continue ;; esac
  cp "$file" "$stage/"
done

results=()
failed=0
for target in "${targets[@]}"; do
  name=${target%+noblynk}
  if [ "$name" = example ]; then
    cp "$src/hardware_example.h" "$stage/hardware_local.h"
  else
    printf '#pragma once\n#define BUDDY_PROFILE %s\n' "$name" > "$stage/hardware_local.h"
  fi
  build=$work/build
  if [ "$target" != "$name" ]; then
    # A different library set. Its own path keeps the other profiles' objects valid.
    build=$work/build-noblynk
    printf '#undef BUDDY_BLYNK\n#define BUDDY_BLYNK 0\n' >> "$stage/hardware_local.h"
  fi
  echo "== $target"
  mkdir -p "$build"
  log=$work/$target.log
  if ! "$cli" compile --jobs "${BUDDY_JOBS:-0}" -b "$fqbn" --build-path "$build" "$stage" > "$log" 2>&1; then
    grep -E 'error|undefined reference' "$log" | head -20 >&2 || tail -20 "$log" >&2
    results+=("$target|-|-|-|COMPILE FAILED")
    failed=1
    continue
  fi
  flash=$(($(wc -c < "$build/DeskBuddy.ino.bin")))
  ram=$(sed -nE 's/^Global variables use ([0-9]+) bytes.*/\1/p' "$log")
  if [ -z "$ram" ]; then echo "No RAM figure in $log" >&2; exit 1; fi
  status=ok
  if [ "$flash" -gt "$max_flash" ]; then status="OVER FLASH BUDGET"; failed=1; fi
  if [ "$ram" -gt "$max_ram" ]; then status="OVER RAM BUDGET"; failed=1; fi
  results+=("$target|$flash|$((flash * 1000 / slot))|$ram|$status")
done

echo
printf '%-24s %10s %7s %10s  %s\n' Profile "App bytes" Slot "RAM bytes" Status
for row in "${results[@]}"; do
  IFS='|' read -r target flash tenths ram status <<< "$row"
  if [ "$tenths" != - ]; then tenths=$((tenths / 10)).$((tenths % 10))%; fi
  printf '%-24s %10s %7s %10s  %s\n' "$target" "$flash" "$tenths" "$ram" "$status"
done
echo "Budgets: $max_flash app bytes of a $slot byte slot, $max_ram bytes static RAM"
exit "$failed"
