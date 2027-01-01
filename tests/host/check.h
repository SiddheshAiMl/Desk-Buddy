#pragma once
#include <stdio.h>
#include <string>
// Tiny assertion helper so the host tests need nothing but a C++20 compiler.
inline int failures = 0;
#define CHECK(...)                                                     \
  do {                                                                 \
    if (!(__VA_ARGS__)) {                                              \
      ++failures;                                                      \
      fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #__VA_ARGS__); \
    }                                                                  \
  } while (0)
inline int report(const char *suite) {
  printf("%s: %s\n", suite, failures ? "FAILED" : "ok");
  return failures != 0;
}
