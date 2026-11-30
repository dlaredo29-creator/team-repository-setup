#include <cassert>
#include <limits.h>
#include "pir_state.h"

int main() {
  PirStateTracker tracker;

  assert(tracker.update(0, false) == PIR_NOBODY);
  assert(tracker.update(100, true) == PIR_DETECTING);
  assert(tracker.update(2099, true) == PIR_DETECTING);
  assert(tracker.update(2100, true) == PIR_RUSHING);
  assert(tracker.update(5099, true) == PIR_RUSHING);
  assert(tracker.update(5100, true) == PIR_UNHURRIED);
  assert(tracker.update(6100, true) == PIR_UNHURRIED);
  assert(tracker.update(6101, true) == PIR_FRANTIC);

  assert(tracker.update(6102, false) == PIR_FRANTIC);
  assert(tracker.update(11099, false) == PIR_FRANTIC);
  assert(tracker.update(11102, false) == PIR_NOBODY);
  assert(tracker.update(11103, true) == PIR_DETECTING);
  assert(tracker.update(13102, true) == PIR_DETECTING);
  assert(tracker.update(13103, true) == PIR_RUSHING);
  assert(tracker.update(16102, true) == PIR_RUSHING);
  assert(tracker.update(16103, true) == PIR_UNHURRIED);
  assert(tracker.update(17103, true) == PIR_UNHURRIED);
  assert(tracker.update(17104, true) == PIR_FRANTIC);
  tracker.reset();
  assert(tracker.update(18000, true) == PIR_DETECTING);
  assert(tracker.update(19999, true) == PIR_DETECTING);
  assert(tracker.update(20000, true) == PIR_RUSHING);

  PirStateTracker wraparoundTracker;
  const unsigned long nearWrap = ULONG_MAX - 1000UL;
  assert(wraparoundTracker.update(nearWrap, true) == PIR_DETECTING);
  assert(wraparoundTracker.update(nearWrap + 2000UL, true) == PIR_RUSHING);
  assert(wraparoundTracker.update(nearWrap + 5000UL, true) == PIR_UNHURRIED);
  assert(wraparoundTracker.update(nearWrap + 6000UL, true) == PIR_UNHURRIED);
  assert(wraparoundTracker.update(nearWrap + 6001UL, true) == PIR_FRANTIC);
  assert(wraparoundTracker.update(nearWrap + 7000UL, false) == PIR_FRANTIC);
  assert(wraparoundTracker.update(nearWrap + 12000UL, false) == PIR_NOBODY);

  PirStateTracker shortMotionTracker;
  assert(shortMotionTracker.update(100, true) == PIR_DETECTING);
  assert(shortMotionTracker.update(500, false) == PIR_DETECTING);
  assert(shortMotionTracker.update(5499, false) == PIR_DETECTING);
  assert(shortMotionTracker.update(5500, false) == PIR_NOBODY);

  PirStateTracker rushingHoldTracker;
  assert(rushingHoldTracker.update(0, true) == PIR_DETECTING);
  assert(rushingHoldTracker.update(2000, true) == PIR_RUSHING);
  assert(rushingHoldTracker.update(2100, false) == PIR_RUSHING);
  assert(rushingHoldTracker.update(7099, false) == PIR_RUSHING);
  assert(rushingHoldTracker.update(7100, false) == PIR_NOBODY);

  PirStateTracker interruptedMotionTracker;
  assert(interruptedMotionTracker.update(0, true) == PIR_DETECTING);
  assert(interruptedMotionTracker.update(5000, true) == PIR_UNHURRIED);
  assert(interruptedMotionTracker.update(5001, false) == PIR_UNHURRIED);
  assert(interruptedMotionTracker.update(5002, true) == PIR_DETECTING);
  assert(interruptedMotionTracker.update(11002, true) == PIR_UNHURRIED);
  assert(interruptedMotionTracker.update(11003, true) == PIR_FRANTIC);
}
