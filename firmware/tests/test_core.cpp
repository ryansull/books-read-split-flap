// Runs the counter logic against simulated drums. Build and run:
//   g++ -std=c++17 -Wall -Wextra -o test_core test_core.cpp && ./test_core
#include "../components/split_flap/core.h"

#include <cstdio>
#include <limits>
#include <string>

using namespace split_flap_core;

static int checks = 0, failures = 0;
#define CHECK(cond) \
  do { \
    checks++; \
    if (!(cond)) { \
      failures++; \
      std::printf("  FAILED line %d: %s\n", __LINE__, #cond); \
    } \
  } while (0)

constexpr uint32_t TICK_US = 200;
constexpr double GEARBOX = 4075.7728;

// A motor, drum and magnet. It follows the coil pattern, as the real one would.
struct Drum {
  double steps_per_turn = GEARBOX;
  double angle = 0;           // half-steps; the magnet's edge is at 0
  double magnet_width = 120;  // half-steps during which the sensor sees it
  bool magnet_fitted = true;
  bool reversed = false;
  int flicker = 0;     // the sensor chatters this far either side of each edge
  int skip_steps = 0;  // steps to lose, as if a flap had jammed
  int last_phase = -1;
  long steps = 0;
  bool went_backwards = false;

  bool sensor() const {
    if (!magnet_fitted)
      return false;
    const bool at_start = angle < flicker || angle > steps_per_turn - flicker;
    if (flicker > 0 && (at_start || std::fabs(angle - magnet_width) < flicker))
      return static_cast<int>(angle) / 3 % 2 == 0;
    return angle < magnet_width;
  }

  void apply(uint8_t coils) {
    static const uint8_t seq[8] = {1, 3, 2, 6, 4, 12, 8, 9};
    int phase = -1;
    for (int i = 0; i < 8; i++)
      if (seq[i] == coils)
        phase = i;
    if (phase < 0)
      return;
    if (last_phase >= 0 && phase != last_phase) {
      const int change = (phase - last_phase + 8) % 8;
      if (change != (reversed ? 7 : 1)) {
        went_backwards = true;
      } else if (skip_steps > 0) {
        skip_steps--;
      } else {
        steps++;
        angle += 1;
        if (angle >= steps_per_turn)
          angle -= steps_per_turn;
      }
    }
    last_phase = phase;
  }

  // How far, in half-steps, the drum is from showing this flap squarely.
  double error_from(int flap, int offset) const {
    double e = std::fmod(angle - (offset + flap * steps_per_turn / FLAPS), steps_per_turn);
    if (e > steps_per_turn / 2)
      e -= steps_per_turn;
    if (e < -steps_per_turn / 2)
      e += steps_per_turn;
    return e;
  }
};

struct Rig {
  Counter counter;
  Drum drums[DIGITS];

  explicit Rig(int stored = -1) {
    const double start[DIGITS] = {500, 3900, 60};  // the last begins on its magnet
    const int offsets[DIGITS] = {100, 35, 2000};
    for (int i = 0; i < DIGITS; i++) {
      drums[i].angle = start[i];
      counter.digit(i).set_offset(offsets[i]);
    }
    counter.begin(stored);
  }
  void tick(uint32_t dt = TICK_US) {
    for (int i = 0; i < DIGITS; i++)
      drums[i].apply(counter.digit(i).tick(dt, drums[i].sensor()));
  }
  // Seconds until everything stops, or -1 if it never does.
  double settle(double limit_s = 60) {
    for (double t = 0; t < limit_s; t += TICK_US / 1e6) {
      tick();
      if (counter.idle())
        return t;
    }
    return -1;
  }
  // What a person would read, from where the drums really are.
  std::string reading(double tolerance = 5) {
    static const char names[] = " 0123456789B";
    std::string out;
    for (int i = 0; i < DIGITS; i++) {
      char c = '?';
      for (int flap = 0; flap < FLAPS; flap++)
        if (std::fabs(drums[i].error_from(flap, counter.digit(i).offset())) <= tolerance)
          c = names[flap % GLYPHS];
      out += c;
    }
    return out;
  }
  std::string go(float value) {
    counter.set_value(value);
    if (settle() < 0)
      return "never stopped";
    return reading();
  }
  bool backwards() const { return drums[0].went_backwards || drums[1].went_backwards || drums[2].went_backwards; }
};

static void test_glyphs() {
  CHECK((glyphs_for(0) == Glyphs{0, 0, 1}));
  CHECK((glyphs_for(7) == Glyphs{0, 0, 8}));
  CHECK((glyphs_for(42) == Glyphs{0, 5, 3}));
  CHECK((glyphs_for(100) == Glyphs{2, 1, 1}));
  CHECK((glyphs_for(105) == Glyphs{2, 1, 6}));
  CHECK((glyphs_for(999) == Glyphs{10, 10, 10}));
}

static void test_counting() {
  Rig rig(0);
  CHECK(rig.settle() > 0);
  CHECK(rig.reading() == "  0");
  CHECK(rig.go(7) == "  7");
  CHECK(rig.go(9) == "  9");
  CHECK(rig.go(10) == " 10");
  CHECK(rig.go(99) == " 99");
  CHECK(rig.go(100) == "100");
  CHECK(rig.go(999) == "999");
  CHECK(rig.go(42) == " 42");  // a falling total
  CHECK(rig.go(0) == "  0");
  CHECK(!rig.backwards());
  CHECK(!rig.counter.fault());
}

static void test_every_value() {
  Rig rig(0);
  rig.settle();
  int wrong = 0;
  for (int v = 1; v <= MAX_VALUE; v++) {
    char want[8];
    std::snprintf(want, sizeof(want), "%3d", v);
    if (rig.go(v) != want)
      wrong++;
  }
  CHECK(wrong == 0);
  CHECK(!rig.backwards());
}

static void test_odd_values() {
  Rig rig(42);
  rig.settle();
  CHECK(rig.reading() == " 42");
  CHECK(!rig.counter.set_value(std::numeric_limits<float>::quiet_NaN()));
  CHECK(!rig.counter.set_value(std::numeric_limits<float>::infinity()));
  CHECK(rig.counter.value() == 42);
  CHECK(!rig.counter.set_value(42));
  CHECK(!rig.counter.set_value(42.3f));
  CHECK(rig.go(42.6f) == " 43");
  CHECK(rig.go(-5) == "  0");
  CHECK(rig.go(5000) == "999");
}

static void test_power_up() {
  Rig fresh;  // nothing stored yet
  CHECK(fresh.settle() > 0);
  CHECK(fresh.reading() == "BBB");
  CHECK(fresh.go(3) == "  3");

  Rig early(5);  // the number arrives while still homing
  for (int i = 0; i < 1000; i++)
    early.tick();
  CHECK(early.go(128) == "128");
}

static void test_change_while_moving() {
  Rig rig(0);
  rig.settle();
  rig.counter.set_value(555);
  for (int i = 0; i < 4000; i++)
    rig.tick();
  CHECK(rig.go(321) == "321");
  CHECK(!rig.backwards());
}

static void test_no_drift() {
  Rig rig(0);
  rig.settle();
  const long before = rig.drums[2].steps;
  double worst = 0;
  int v = 0;
  while ((rig.drums[2].steps - before) / GEARBOX < 1000) {
    v = (v + 7) % 1000;
    rig.counter.set_value(v);
    if (rig.settle() < 0)
      break;
    const Digit &d = rig.counter.digit(2);
    worst = std::max(worst, std::fabs(rig.drums[2].error_from(d.flap(), d.offset())));
  }
  CHECK((rig.drums[2].steps - before) / GEARBOX >= 1000);
  CHECK(worst < 3);
  std::printf("  worst error over 1000 turns: %.2f half-steps (one flap is %.0f)\n", worst, GEARBOX / FLAPS);
}

static void test_offsets() {
  // Whatever the calibration, including flaps right beside the magnet, no move
  // may take more than about half a turn: the drum has two of everything.
  int wrong = 0;
  long longest = 0;
  for (int offset = 0; offset < 4076; offset += 7) {
    Rig rig(0);
    for (int i = 0; i < DIGITS; i++)
      rig.counter.digit(i).set_offset(offset);
    rig.settle();
    for (int v : {1, 2, 3, 4, 5, 6, 7, 8, 9, 0}) {
      const long before = rig.drums[2].steps;
      const std::string want = std::string("  ") + char('0' + v);
      if (rig.go(v) != want)
        wrong++;
      longest = std::max(longest, rig.drums[2].steps - before);
    }
  }
  CHECK(wrong == 0);
  CHECK(longest < GEARBOX / 2);
  std::printf("  longest single move: %ld half-steps\n", longest);

  Rig rig(8);
  rig.settle();
  rig.counter.digit(2).set_offset(1950);  // calibrating moves the drum at once
  CHECK(rig.settle() > 0);
  CHECK(rig.reading() == "  8");
}

static void test_flap_beside_magnet() {
  // Configured for a 64:1 gearbox but fitted with the usual one, so the magnet
  // arrives early, just before the target. That must not cost an extra turn.
  Rig rig(0);
  MotorConfig config;
  config.steps_per_turn = 4096;
  for (int i = 0; i < DIGITS; i++) {
    rig.counter.digit(i).configure(config);
    rig.counter.digit(i).set_offset(4086);
  }
  rig.settle();
  long longest = 0;
  for (int v : {9, 0, 9, 0, 9, 0, 5, 0}) {
    const long before = rig.drums[2].steps;
    rig.counter.set_value(v);
    rig.settle();
    longest = std::max(longest, rig.drums[2].steps - before);
  }
  // 0 -> 9 is nine flaps, 9 -> 0 is three.
  CHECK(longest < 10 * GEARBOX / FLAPS);

  // Aim straight at the first flap, a few steps short of the magnet.
  Digit digit;
  digit.configure(config);
  digit.set_offset(4090);
  Drum drum;
  drum.angle = 3000;
  digit.show(GLYPH_BOOK);
  digit.home();
  auto run = [&]() {
    for (int i = 0; i < 400000 && !digit.idle(); i++)
      drum.apply(digit.tick(TICK_US, drum.sensor()));
  };
  run();
  longest = 0;
  for (int glyph : {GLYPH_BLANK, GLYPH_BOOK, GLYPH_BLANK, GLYPH_BOOK, GLYPH_BLANK}) {
    const long before = drum.steps;
    digit.show(glyph);
    run();
    longest = std::max(longest, drum.steps - before);
  }
  CHECK(longest < GEARBOX / 2);
}

static void test_missing_magnet() {
  Rig rig(0);
  rig.settle();
  rig.drums[1].magnet_fitted = false;
  const long before = rig.drums[1].steps;
  for (int v = 0; v < 400 && !rig.counter.fault(); v++)
    rig.go(v * 10 % 1000);
  CHECK(rig.counter.digit(1).state() == State::FAULT);
  CHECK((rig.drums[1].steps - before) / GEARBOX < 2.6);
  // The other digits carry on, and the failed one stays still.
  const long stopped = rig.drums[1].steps;
  CHECK(rig.go(505)[2] == '5');
  CHECK(rig.drums[1].steps == stopped);
  // Refit the magnet and re-home.
  rig.drums[1].magnet_fitted = true;
  rig.counter.home();
  CHECK(rig.settle() > 0);
  CHECK(!rig.counter.fault());
  CHECK(rig.reading() == "505");

  Rig dead(0);  // never finds it at all
  dead.drums[0].magnet_fitted = false;
  const double seconds = dead.settle();
  CHECK(seconds > 0 && seconds < 12);
  CHECK(dead.counter.digit(0).state() == State::FAULT);
  CHECK(dead.drums[0].steps <= GEARBOX * 1.5 + 2);
}

static void test_drum_shifts_at_rest() {
  // The gears have play, so a resting drum can roll onto its magnet while the
  // other digits are still turning. It must still be seen on the next turn.
  int faults = 0;
  for (int offset = 4020; offset < 4076; offset += 5) {
    Digit digit;
    digit.configure(MotorConfig{});
    digit.set_offset(offset);
    Drum drum;
    drum.angle = 300;
    auto run = [&]() {
      for (int i = 0; i < 400000 && !digit.idle(); i++)
        drum.apply(digit.tick(TICK_US, drum.sensor()));
    };
    digit.show(GLYPH_BLANK);
    digit.home();
    run();
    for (int g = 1; g <= 3 * FLAPS; g++) {
      digit.show(g % GLYPHS);
      run();
      if (g == GLYPHS) {
        drum.angle = std::fmod(drum.angle + 60, GEARBOX);
        for (int i = 0; i < 1000; i++)
          drum.apply(digit.tick(TICK_US, drum.sensor()));
      }
    }
    if (digit.state() != State::READY)
      faults++;
  }
  CHECK(faults == 0);
}

static void test_fault_clears_on_new_number() {
  Rig rig(5);
  rig.drums[2].magnet_fitted = false;
  rig.settle();
  CHECK(rig.counter.fault());
  rig.drums[2].magnet_fitted = true;
  CHECK(rig.go(6) == "  6");
  CHECK(!rig.counter.fault());
}

static void test_check_on_change() {
  // Knock every drum by three flaps. The next number must be right on all three,
  // the hundreds included, and the check must not cost much time.
  Rig rig(105);
  rig.counter.set_check_on_change(true);
  rig.settle();
  for (auto &drum : rig.drums)
    drum.angle = std::fmod(drum.angle + 3 * GEARBOX / FLAPS, GEARBOX);
  CHECK(rig.reading() != "105");
  rig.counter.set_value(106);
  const double seconds = rig.settle();
  CHECK(seconds > 0 && seconds < 12);
  CHECK(rig.reading() == "106");
  CHECK(!rig.backwards());

  // All three stopped by a fault: one new number brings them all back.
  for (auto &drum : rig.drums)
    drum.magnet_fitted = false;
  rig.go(107);
  CHECK(rig.counter.fault());
  for (auto &drum : rig.drums)
    drum.magnet_fitted = true;
  CHECK(rig.go(108) == "108");
  CHECK(!rig.counter.fault());

  // Several changes in a row, some of them while it is still looking for home.
  for (int v = 109; v < 130; v++) {
    rig.counter.set_value(v);
    for (int i = 0; i < 3000; i++)
      rig.tick();
  }
  CHECK(rig.settle() > 0);
  CHECK(rig.reading() == "129");
  // An unchanged number moves nothing.
  const long before = rig.drums[2].steps;
  CHECK(rig.go(129) == "129");
  CHECK(rig.drums[2].steps == before);
}

static void test_lost_steps() {
  Rig rig(0);
  rig.settle();
  rig.drums[2].skip_steps = 200;  // more than a whole flap
  rig.go(5);
  // Wrong for now, but right again after the magnet next passes.
  for (int v : {1, 6, 2, 7})
    rig.go(v);
  CHECK(rig.reading() == "  7");
  CHECK(!rig.counter.fault());
}

static void test_other_gearbox() {
  Rig rig(0);  // some 28BYJ-48 motors are exactly 64:1
  for (auto &drum : rig.drums)
    drum.steps_per_turn = 4096;
  rig.settle();
  int wrong = 0;
  for (int v = 1; v < 200; v++) {
    char want[8];
    std::snprintf(want, sizeof(want), "%3d", v);
    rig.counter.set_value(v);
    rig.settle();
    if (rig.reading(25) != want)  // still well inside one flap
      wrong++;
  }
  CHECK(wrong == 0);
}

static void test_noise_and_stalls() {
  Rig rig(0);
  rig.settle();
  rig.counter.set_value(888);
  for (int i = 0; i < 200000 && !rig.counter.idle(); i++) {
    // A false pulse now and then, long enough to pass the debounce.
    const bool noise = i % 5000 < 20;
    for (int d = 0; d < DIGITS; d++)
      rig.drums[d].apply(rig.counter.digit(d).tick(i % 3000 == 0 ? 60000 : TICK_US, noise || rig.drums[d].sensor()));
  }
  CHECK(rig.counter.idle());
  CHECK(rig.reading() == "888");
}

static void test_noise_anywhere() {
  // One false pulse at each point of a turn must never leave a wrong number.
  int wrong = 0;
  for (int at = 0; at < 3700; at += 50) {
    Rig rig(0);
    rig.settle();
    bool sent = false;
    for (int v : {4, 8, 1, 5, 9, 2}) {
      rig.counter.set_value(v);
      for (int i = 0; i < 400000 && !rig.counter.idle(); i++) {
        const bool noise = !sent && rig.counter.digit(2).position() >= at;
        for (int n = 0; n < (noise ? 20 : 1); n++)
          for (int d = 0; d < DIGITS; d++)
            rig.drums[d].apply(rig.counter.digit(d).tick(TICK_US, (noise && d == 2) || rig.drums[d].sensor()));
        sent = sent || noise;
      }
      if (rig.reading() != std::string("  ") + char('0' + v))
        wrong++;
    }
  }
  CHECK(wrong == 0);
}

static void test_flickering_sensor() {
  // The sensor may chatter as the magnet comes and goes, and a drum may rest
  // anywhere near it. Homing must always use the same edge.
  int wrong = 0, faults = 0;
  for (int offset = 0; offset < 4076; offset += 37) {
    Rig rig(0);
    rig.counter.set_check_on_change(true);
    for (int d = 0; d < DIGITS; d++) {
      rig.drums[d].magnet_width = 340;
      rig.drums[d].flicker = 12;
      rig.drums[d].angle = std::fmod(offset + 1300.0 * d, GEARBOX);
      rig.counter.digit(d).set_offset(offset);
    }
    rig.settle();
    for (int v : {1, 10, 11, 100, 101, 999, 1000 - 2}) {
      char want[8];
      std::snprintf(want, sizeof(want), "%3d", v);
      rig.counter.set_value(v);
      rig.settle();
      if (rig.reading(20) != want)
        wrong++;
      if (rig.counter.fault())
        faults++;
    }
  }
  CHECK(wrong == 0);
  CHECK(faults == 0);
}

static void test_self_test() {
  Rig rig(37);
  rig.settle();
  const long before = rig.drums[0].steps;
  rig.counter.start_test();
  CHECK(!rig.counter.idle());
  const double seconds = rig.settle();
  CHECK(seconds > 10 && seconds < 40);
  CHECK(std::fabs(rig.drums[0].steps - before - GEARBOX) < 5);
  CHECK(rig.reading() == " 37");
}

static void test_reverse_and_coils() {
  Digit digit;
  MotorConfig config;
  config.reverse = true;
  digit.configure(config);
  digit.home();
  Drum drum;
  drum.reversed = true;
  drum.angle = 3000;
  for (int i = 0; i < 200000 && !digit.idle(); i++)
    drum.apply(digit.tick(TICK_US, drum.sensor()));
  CHECK(digit.idle());
  CHECK(!drum.went_backwards);
  CHECK(digit.tick(TICK_US, false) == 0);  // off when idle
}

int main() {
  struct {
    const char *name;
    void (*run)();
  } tests[] = {
      {"numbers to flaps", test_glyphs},
      {"counting up and down", test_counting},
      {"every value 1-999", test_every_value},
      {"unavailable and out-of-range values", test_odd_values},
      {"power-up", test_power_up},
      {"change while moving", test_change_while_moving},
      {"no drift over 1000 turns", test_no_drift},
      {"any calibration offset", test_offsets},
      {"flap beside the magnet", test_flap_beside_magnet},
      {"missing magnet", test_missing_magnet},
      {"drum shifts at rest", test_drum_shifts_at_rest},
      {"fault clears on a new number", test_fault_clears_on_new_number},
      {"check on every change", test_check_on_change},
      {"lost steps", test_lost_steps},
      {"64:1 gearbox", test_other_gearbox},
      {"sensor noise and long pauses", test_noise_and_stalls},
      {"a false pulse at any point", test_noise_anywhere},
      {"a flickering sensor", test_flickering_sensor},
      {"self test", test_self_test},
      {"reversed motor, coils off", test_reverse_and_coils},
  };
  for (auto &t : tests) {
    const int before = failures;
    t.run();
    std::printf("%s  %s\n", failures == before ? "ok  " : "FAIL", t.name);
  }
  std::printf("%d checks, %d failed\n", checks, failures);
  return failures ? 1 : 0;
}
