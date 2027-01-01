#pragma once
// Blynk is optional. Without it this stand-in reports "not connected", which
// every caller already handles.
#if BUDDY_BLYNK
#include <BlynkSimpleEsp32_SSL.h>
#else
struct NoCloud {
  bool connected() const { return false; }
  template <class... Args> void virtualWrite(Args &&...) {}
  void run() {}
  bool connect(unsigned long) { return false; }
  void config(const char *) {}
} Blynk;
#endif
