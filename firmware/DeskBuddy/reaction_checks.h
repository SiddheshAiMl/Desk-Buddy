#pragma once
// Exercise the same state transitions at compile time without waiting hours.
constexpr bool checkReactions() {
  using enum Reaction;
  Personality p;
  p.report(true, false, 300000);
  p.update(300000, true, true, false);
  if (p.effect != Searching) return false;
  p.update(305000, true, true, false);
  if (p.current(true,true,false) != Nap || p.current(true,false,false) != Normal) return false;
  p.report(false,false,306000);
  if (p.effect != Hello) return false;
  p.report(true,false,700000);
  p.update(700000,true,true,false);
  p.update(Personality::hour,true,true,false);
  if (p.effect != Play) return false;
  p.report(false,false,3*Personality::hour);
  if (p.effect != Excited) return false;
  p.cancel();
  if (p.current(true,true,true) != Dance || p.current(false,true,true) != Normal) return false;
  Personality q;
  q.pet(1000); q.pet(2500); q.pet(3900);
  if (q.effect != Grumpy) return false;
  q.report(false,true,4000);
  q.update(8000,true,true,false);
  if (q.effect != Worried) return false;
  q.update(15000,true,true,false);
  q.report(false,true,16000);
  q.update(16000,true,true,false);
  if (q.effect != Normal) return false;
  q.calendar(1,101,0,17000);
  if (q.effect != Bedtime) return false;
  q.cancel();
  q.calendar(1,101,1,18000);
  if (q.effect != Normal) return false;
  q.birthday = 229;
  q.calendar(2,229,7,20000);
  if (q.effect != Birthday) return false;
  q.cancel();
  q.calendar(2,229,8,34000);
  if (q.effect != Normal) return false;
  q.show(Dizzy,0xfffffff0u,3600);
  q.update(3600,true,true,false);
  return q.effect == Normal;
}
static_assert(checkReactions());
static_assert(birthdayValid(229) && birthdayValid(1231) && !birthdayValid(230) &&
              !birthdayValid(431) && !birthdayValid(1301));
