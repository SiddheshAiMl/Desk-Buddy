#include "check.h"
#include "../../firmware/DeskBuddy/peripheral.h"
using Hardware::Health;
using Hardware::State;

int main() {
  Health off;
  CHECK(off.state == State::Disabled && !off.due(0) && !off.due(0xffffffffu));

  Health h;
  h.probed(false, 0);
  CHECK(h.state == State::Unavailable && !h.ready());
  CHECK(!h.due(4999) && h.due(5000));
  // Bounded work: a panel that stays missing costs few probes per hour.
  int probes = 0;
  for (uint32_t now = 0; now < 3600000; now += 5)
    if (h.due(now)) { ++probes; h.probed(false, now); }
  CHECK(probes > 55 && probes < 70);
  h.probed(true, 4000000);
  CHECK(h.ready() && !h.due(5000000));

  CHECK(h.transferred(false, 1) && h.transferred(false, 2));
  CHECK(h.transferred(true, 3));  // a good transfer forgives earlier ones
  CHECK(h.transferred(false, 4) && h.transferred(false, 5));
  CHECK(!h.transferred(false, 6));
  CHECK(h.state == State::Faulted && !h.ready() && !h.due(7) && h.due(5006));
  h.probed(false, 5006);
  CHECK(h.state == State::Faulted);  // still a fault, not "never seen"

  // A panel that answers probes but never takes a frame must back off too.
  Health flaky;
  flaky.probed(true, 0);
  int cycles = 0;
  for (uint32_t now = 0; now < 3600000; now += 65) {
    if (flaky.ready()) flaky.transferred(false, now);
    else if (flaky.due(now)) { ++cycles; flaky.probed(true, now); }
  }
  CHECK(cycles > 55 && cycles < 70);

  Health wrap;
  wrap.probed(false, 0xfffffff0u);
  CHECK(!wrap.due(0xfffffff5u) && wrap.due(5000));
  CHECK(std::string(name(State::Unsupported)) == "unsupported");
  return report("peripheral");
}
