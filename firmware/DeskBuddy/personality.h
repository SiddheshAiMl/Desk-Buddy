#pragma once
#include <stdint.h>

// All transient behavior is separate from persisted page, timer and sleep settings.
enum class Reaction : uint8_t {
  Normal, Hello, Searching, Nap, Excited, Grumpy, Win, Worried, Bedtime,
  Dance, Play, Chat, Mail, Social, Calendar, Game, Ping, Birthday, Dizzy
};

constexpr bool birthdayValid(int date) {
  int month = date / 100, day = date % 100;
  return !date || (month >= 1 && month <= 12 && day >= 1 &&
      day <= (month == 2 ? 29 : (month == 4 || month == 6 || month == 9 || month == 11) ? 30 : 31));
}

struct Personality {
  static constexpr uint32_t minute = 60000, hour = 60 * minute;
  Reaction effect = Reaction::Normal;
  uint32_t start = 0, duration = 0, lastTouch = 0, lastPlay = 0;
  uint32_t lastReport = 0, awayAt = 0, tapsAt = 0;
  int taps = 0, birthday = 0, birthdayDay = 0, bedtimeDay = 0;
  bool known = false, inactive = false, away = false, low = false, warn = false;

  constexpr void cancel() { effect = Reaction::Normal; duration = 0; }
  constexpr void show(Reaction next, uint32_t now, uint32_t ms) {
    effect = next;
    start = now;
    duration = ms;
  }
  constexpr void arrive(uint32_t now) {
    bool longAbsence = now - awayAt >= 2 * hour;
    away = false;
    show(longAbsence ? Reaction::Excited : Reaction::Hello, now,
         longAbsence ? 6000 : 3000);
  }
  constexpr void attention(uint32_t now) {
    lastTouch = lastPlay = now;
    cancel();
    if (away) arrive(now);
  }
  constexpr void pet(uint32_t now) {
    if (!taps || now - tapsAt > 6000) {
      tapsAt = now;
      taps = 0;
    }
    if (++taps == 3) {
      show(Reaction::Grumpy, now, 4000);
      taps = 0;
    }
  }
  constexpr void report(bool idle, bool batteryLow, uint32_t now) {
    known = true;
    inactive = idle;
    lastReport = now;
    if (!idle && away) arrive(now);
    if (!batteryLow) warn = false;
    else if (!low) warn = true;
    low = batteryLow;
  }
  constexpr void update(uint32_t now, bool awake, bool onFace, bool playing) {
    if (duration && now - start >= duration) cancel();
    if (!awake) { cancel(); return; }
    if (duration) return;
    if (warn && now - lastReport < minute) {
      warn = false;
      show(Reaction::Worried, now, 4800);
      return;
    }
    if (!onFace) return;
    if (!away && !playing && known && (inactive || now - lastReport >= 5 * minute)
        && now - lastTouch >= 5 * minute) {
      away = true;
      awayAt = now;
      show(Reaction::Searching, now, 4200);
    } else if (!playing && now - lastTouch >= hour && now - lastPlay >= 10 * minute) {
      lastPlay = now;
      show(Reaction::Play, now, 7800);
    }
  }
  constexpr Reaction current(bool awake, bool onFace, bool playing) const {
    if (!awake) return Reaction::Normal;
    if (duration) return effect;
    if (!onFace) return Reaction::Normal;
    return playing ? Reaction::Dance : away ? Reaction::Nap : Reaction::Normal;
  }
  constexpr void calendar(int dayKey, int mmdd, int hourOfDay, uint32_t now) {
    if (duration || away) return;
    if (birthday && birthday == mmdd && birthdayDay != dayKey) {
      birthdayDay = dayKey;
      show(Reaction::Birthday, now, 12000);
    } else if (hourOfDay < 4 && bedtimeDay != dayKey && birthday != mmdd) {
      bedtimeDay = dayKey;
      show(Reaction::Bedtime, now, 6000);
    }
  }
};


constexpr int sceneFace(Reaction r, int t) {
  using enum Reaction;
  switch (r) {
    case Hello: return t<8 ? 16 : t<16 ? 17 : 8;
    case Searching: return (t/7)%2 ? 17 : 16;
    case Nap: case Bedtime: return 5;
    case Excited: return (t/8)%2 ? 1 : 7;
    case Grumpy: return 4;
    case Worried: return 20;
    case Dance: return (t/8)%2 ? 1 : 3;
    case Social: return 7;
    case Chat: return 8;
    case Mail: return 21;
    case Calendar: return 9;
    case Game: return 23;
    case Dizzy: return 6;
    case Birthday: case Win: case Play: return 1;
    default: return 11;
  }
}
constexpr const char *sceneCaption(Reaction r) {
  using enum Reaction;
  switch (r) {
    case Excited: return "Missed you";
    case Grumpy: return "Hey!";
    case Worried: return "Laptop low";
    case Bedtime: return "Time 4 bed";
    case Chat: return "Message";
    case Social: return "Social";
    case Mail: return "Mail";
    case Calendar: return "Calendar";
    case Game: return "Game";
    case Ping: return "New alert";
    default: return nullptr;
  }
}

constexpr const char *sceneName(Reaction r) {
  using enum Reaction;
  switch (r) {
    case Normal: return "";
    case Hello: return "Welcome back";
    case Searching: return "Looking around";
    case Nap: return "Napping";
    case Win: return "Focus complete";
    case Dance: return "Dancing";
    case Play: return "Solo game";
    case Birthday: return "Happy birthday";
    case Dizzy: return "Dizzy";
    default: return sceneCaption(r);
  }
}
