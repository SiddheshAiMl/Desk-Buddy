#pragma once
#include <stdint.h>
// Turns samples of one touch pad into taps and holds.
struct Gesture {
  int taps = 0, duration = 0;  // a hold has no taps and lasts at least 1000 ms
  constexpr explicit operator bool() const { return taps || duration; }
};
struct TapDecoder {
  bool raw = false, down = false;
  uint32_t edge = 0, start = 0, end = 0;
  int taps = 0;

  constexpr Gesture update(bool sample, uint32_t now) {
    if (raw != sample) {
      raw = sample;
      edge = now;
    }
    if (raw != down && now - edge > 30) {
      down = raw;
      if (down) start = now;
      else if (now - start >= 1000) {
        taps = 0;
        return {0, int(now - start)};
      } else {
        end = now;
        ++taps;
      }
    }
    if (!raw && !down && taps && now - end > 330) {
      Gesture done{taps, 0};
      taps = 0;
      return done;
    }
    return {};
  }
};
