#pragma once
#include <stdint.h>
// Lifecycle of an optional part. "Configured" means the profile lists it and
// software has no way to confirm it, as with an LED or a touch pad.
namespace Hardware {
enum class State : uint8_t {
  Disabled, Configured, Detected, Available, Unavailable, Faulted, Unsupported
};
constexpr const char *name(State s) {
  switch (s) {
    case State::Disabled: return "disabled";
    case State::Configured: return "configured";
    case State::Detected: return "detected";
    case State::Available: return "available";
    case State::Unavailable: return "unavailable";
    case State::Faulted: return "faulted";
    default: return "unsupported";
  }
}
// Decides when to look for a missing part again, so it can't stall the loop.
struct Health {
  static constexpr uint32_t firstWait = 5000, longestWait = 60000;
  static constexpr int tolerance = 3;
  State state = State::Disabled;
  uint32_t nextProbe = 0, wait = firstWait;
  int misses = 0;

  constexpr bool ready() const { return state == State::Available; }
  constexpr bool due(uint32_t now) const {
    return (state == State::Unavailable || state == State::Faulted) &&
           int32_t(now - nextProbe) >= 0;
  }
  constexpr void probed(bool found, uint32_t now) {
    if (found) {
      state = State::Available;
      misses = 0;
      return;
    }
    if (state != State::Faulted) state = State::Unavailable;
    postpone(now);
  }
  // Returns false once repeated failures take the part out of service.
  constexpr bool transferred(bool ok, uint32_t now) {
    if (ok) {
      misses = 0;
      wait = firstWait;  // only real work proves the part is back
    } else if (++misses >= tolerance) {
      state = State::Faulted;
      misses = 0;
      postpone(now);
    }
    return ready();
  }
  constexpr void postpone(uint32_t now) {
    nextProbe = now + wait;
    wait = wait * 2 > longestWait ? longestWait : wait * 2;
  }
};
}  // namespace Hardware
