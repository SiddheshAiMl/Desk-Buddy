#include "check.h"
#include "../../firmware/DeskBuddy/gestures.h"
#include <vector>
using Result = std::vector<std::pair<int, int>>;
struct Press { uint32_t at, length; };

// Poll every 5 ms like loop() and collect the decoded gestures.
static Result play(std::vector<Press> presses, uint32_t end, uint32_t origin = 0) {
  TapDecoder d;
  Result out;
  for (uint32_t t = 0; t <= end; t += 5) {
    bool level = false;
    for (auto p : presses) level |= t >= p.at && t < p.at + p.length;
    if (auto g = d.update(level, origin + t)) out.push_back({g.taps, g.duration});
  }
  return out;
}

int main() {
  CHECK(play({}, 10000).empty());
  CHECK(play({{100, 20}}, 2000).empty());  // noise below the 30 ms debounce
  CHECK(play({{100, 80}}, 2000) == Result{{1, 0}});
  CHECK(play({{100, 80}, {300, 80}}, 2000) == Result{{2, 0}});
  CHECK(play({{100, 80}, {900, 80}}, 3000) == Result{{1, 0}, {1, 0}});
  std::vector<Press> six;
  for (uint32_t i = 0; i < 6; ++i) six.push_back({100 + i * 200, 80});
  CHECK(play(six, 4000) == Result{{6, 0}});
  for (uint32_t hold : {1000u, 2000u, 3000u}) {
    auto r = play({{100, hold}}, 6000);
    CHECK(r.size() == 1 && r[0].first == 0);
    CHECK(r[0].second >= int(hold) - 5 && r[0].second <= int(hold) + 5);
  }
  CHECK(play({{100, 80}}, 2000, 0xffffff00u) == Result{{1, 0}});  // millis() rollover
  return report("gestures");
}
