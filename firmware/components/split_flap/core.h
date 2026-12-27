// Split-flap counter logic. Plain C++17 with no ESPHome or hardware dependency,
// so tests/test_core.cpp can run it on any computer.
//
// Each drum carries 24 flaps: two identical runs of blank, 0-9 and a book icon.
// The drum only ever turns forwards, because flaps can't fall backwards.
//
// Positions are half-steps since the magnet last reached the sensor. A turn is
// not a whole number of steps (~4075.77), so targets are worked out in floating
// point and the count restarts at every magnet pass. Rounding never builds up.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace split_flap_core {

constexpr int DIGITS = 3;
constexpr int FLAPS = 24;
constexpr int GLYPHS = 12;  // one run; the drum holds two
constexpr int MAX_VALUE = 999;

// Order of the flaps on the drum.
constexpr int GLYPH_BLANK = 0;
constexpr int GLYPH_ZERO = 1;  // digits 0-9 are glyphs 1-10
constexpr int GLYPH_BOOK = 11;

using Glyphs = std::array<int, DIGITS>;

// Hundreds, tens, units, with leading zeros left blank.
inline Glyphs glyphs_for(int value) {
  Glyphs out{};
  bool leading = true;
  int divisor = 100;
  for (int i = 0; i < DIGITS; i++, divisor /= 10) {
    const int digit = value / divisor % 10;
    if (digit != 0 || i == DIGITS - 1)
      leading = false;
    out[i] = leading ? GLYPH_BLANK : GLYPH_ZERO + digit;
  }
  return out;
}

struct MotorConfig {
  // 28BYJ-48 half-steps per output turn: 64 x (32 x 22 x 26 x 31) / (9 x 11 x 9 x 10).
  double steps_per_turn = 4075.7728;
  uint32_t cruise_us = 1667;  // about 600 half-steps/s, 8.8 rpm
  uint32_t start_us = 3500;
  int ramp_steps = 40;
  bool reverse = false;
};

enum class State : uint8_t { HOMING, READY, FAULT };

class Digit {
 public:
  void configure(const MotorConfig &config) { this->config_ = config; }

  // Steps from the magnet's edge to the first blank flap showing cleanly.
  void set_offset(int offset) {
    if (offset == this->offset_)
      return;
    this->offset_ = offset;
    if (this->state_ == State::READY && this->test_left_ == 0)
      this->retarget_(EXACT_TOLERANCE);
  }
  int offset() const { return this->offset_; }

  void show(int glyph) {
    if (glyph == this->glyph_)
      return;
    this->glyph_ = glyph;
    // A new number is a good moment to try a stopped drum again.
    if (this->state_ == State::FAULT)
      this->home();
    if (this->state_ == State::READY && this->test_left_ == 0)
      this->retarget_(this->remaining_ > 0 ? EXACT_TOLERANCE : this->flap_steps_() / 4);
  }

  // Forget the position and look for the magnet again. Also clears a fault.
  void home() {
    this->state_ = State::HOMING;
    this->position_ = 0;
    this->remaining_ = 0;
    this->test_left_ = 0;
    this->clear_steps_ = 0;
    this->start_moving_();
  }

  // Drop every flap once, pausing on each, and finish on the current glyph.
  void start_test() {
    if (this->state_ != State::READY || this->test_left_ > 0)
      return;
    this->test_left_ = FLAPS;
    if (this->remaining_ == 0)
      this->dwell_us_ = TEST_DWELL_US;
  }

  // Advance time. Returns the coil pattern (bit 0 = IN1); 0 means switched off.
  uint8_t tick(uint32_t elapsed_us, bool magnet) {
    if (this->state_ == State::FAULT)
      return 0;

    // After a long gap (a flash write, say) the motor has stopped, so ramp again
    // rather than trying to catch up.
    if (elapsed_us > STALL_US) {
      elapsed_us = 0;
      this->ramp_ = 0;
      this->clock_us_ = 0;
    }

    // Don't look at the sensor while the coils are off. The gears have some play,
    // so a resting drum can shift onto the magnet. Noticing that here would use up
    // the edge, and the next turn would end in a false fault.
    if ((this->energised_ || this->moving_()) && this->magnet_arrived_(magnet))
      this->on_magnet_();

    if (this->moving_()) {
      this->energised_ = true;
      this->hold_us_ = 0;
      this->clock_us_ += elapsed_us;
      const uint32_t interval = this->interval_us_();
      if (this->clock_us_ >= interval) {
        this->clock_us_ = std::min(this->clock_us_ - interval, interval / 2);
        this->step_();
        if (this->state_ == State::FAULT)
          return 0;
      }
    } else {
      this->ramp_ = 0;
      this->clock_us_ = 0;
      if (this->test_left_ > 0) {
        this->run_test_(elapsed_us);
      } else if (this->energised_) {
        // Let the drum settle before letting go.
        this->hold_us_ += elapsed_us;
        if (this->hold_us_ >= HOLD_US)
          this->energised_ = false;
      }
    }
    return this->energised_ ? this->coils_() : 0;
  }

  State state() const { return this->state_; }
  bool idle() const {
    return this->state_ == State::FAULT || (!this->moving_() && this->test_left_ == 0 && !this->energised_);
  }
  // Flap at the front, 0-23. Only meaningful when READY and idle.
  int flap() const { return this->flap_; }
  int position() const { return this->position_; }
  // Steps counted over the last full turn minus the expected number. A large
  // figure means missed steps or a different gearbox.
  int last_turn_error() const { return this->turn_error_; }

 protected:
  static constexpr double EXACT_TOLERANCE = 2.0;
  static constexpr uint32_t STALL_US = 20000;
  static constexpr uint32_t HOLD_US = 150000;
  static constexpr uint32_t TEST_DWELL_US = 600000;
  static constexpr uint32_t DEBOUNCE_TICKS = 16;  // 3 ms, or two steps

  double flap_steps_() const { return this->config_.steps_per_turn / FLAPS; }
  bool moving_() const { return this->state_ == State::HOMING || this->remaining_ > 0; }

  void start_moving_() {
    this->ramp_ = 0;
    this->clock_us_ = 0;
    this->energised_ = true;
  }

  // Forward distance to a flap, from 0 up to one turn.
  double distance_to_(int flap) const {
    const double turn = this->config_.steps_per_turn;
    double d = std::fmod(this->offset_ + flap * this->flap_steps_() - this->position_, turn);
    return d < 0 ? d + turn : d;
  }

  // Pick whichever of the glyph's two flaps comes up first. `tolerance` is how
  // far past a flap still counts as already showing it.
  void retarget_(double tolerance) {
    double best = 2 * this->config_.steps_per_turn;
    for (int flap = this->glyph_; flap < FLAPS; flap += GLYPHS) {
      double d = this->distance_to_(flap);
      if (d > this->config_.steps_per_turn - tolerance)
        d = 0;
      if (d < best) {
        best = d;
        this->flap_ = flap;
      }
    }
    this->remaining_ = static_cast<int>(std::lround(best));
  }

  void on_magnet_() {
    const double turn = this->config_.steps_per_turn;
    if (this->state_ == State::HOMING) {
      // Some sensors flicker as the magnet leaves too, and a drum often rests
      // right there. Only trust an edge after a clear stretch of one flap.
      if (this->clear_steps_ < this->flap_steps_())
        return;
      this->position_ = 0;
      this->state_ = State::READY;
      this->retarget_(EXACT_TOLERANCE);
      return;
    }
    // Lost steps make the magnet late, never early. More than two flaps early is
    // electrical noise, so ignore it.
    if (this->position_ < turn - 2 * this->flap_steps_())
      return;
    this->turn_error_ = static_cast<int>(std::lround(this->position_ - turn));
    this->position_ = 0;
    // Correct the distance still to go. Taking the answer nearest to the old one
    // means a flap right beside the magnet never costs an extra turn.
    if (this->remaining_ > 0) {
      const double d = this->distance_to_(this->flap_);
      const double turns = std::round((this->remaining_ - d) / turn);
      this->remaining_ = std::max(0, static_cast<int>(std::lround(d + turns * turn)));
    }
  }

  void step_() {
    this->phase_ = (this->phase_ + (this->config_.reverse ? 7 : 1)) % 8;
    this->position_++;
    this->clear_steps_ = this->magnet_ ? 0 : this->clear_steps_ + 1;
    if (this->ramp_ < this->config_.ramp_steps)
      this->ramp_++;
    if (this->state_ == State::READY)
      this->remaining_--;
    if (this->position_ > this->config_.steps_per_turn * 1.5) {
      this->state_ = State::FAULT;
      this->remaining_ = 0;
      this->test_left_ = 0;
      this->energised_ = false;
    }
  }

  void run_test_(uint32_t elapsed_us) {
    this->dwell_us_ += elapsed_us;
    if (this->dwell_us_ < TEST_DWELL_US)
      return;
    this->dwell_us_ = 0;
    if (--this->test_left_ == 0) {
      this->retarget_(this->flap_steps_() / 4);
      return;
    }
    this->flap_ = (this->flap_ + 1) % FLAPS;
    this->remaining_ = static_cast<int>(std::lround(this->distance_to_(this->flap_)));
  }

  uint32_t interval_us_() const {
    int n = this->ramp_;
    if (this->state_ == State::READY && this->remaining_ < n)
      n = this->remaining_;
    const auto &c = this->config_;
    if (c.ramp_steps <= 0 || c.start_us <= c.cruise_us)
      return c.cruise_us;
    return c.start_us - (c.start_us - c.cruise_us) * n / c.ramp_steps;
  }

  uint8_t coils_() const {
    static constexpr uint8_t HALF_STEP[8] = {0b0001, 0b0011, 0b0010, 0b0110, 0b0100, 0b1100, 0b1000, 0b1001};
    return HALF_STEP[this->phase_];
  }

  // True once each time the magnet reaches the sensor.
  bool magnet_arrived_(bool level) {
    if (!this->magnet_known_) {
      this->magnet_known_ = true;
      this->magnet_ = level;
      return false;
    }
    if (level == this->magnet_) {
      this->debounce_ = 0;
      return false;
    }
    if (++this->debounce_ < DEBOUNCE_TICKS)
      return false;
    this->debounce_ = 0;
    this->magnet_ = level;
    return level;
  }

  MotorConfig config_{};
  State state_{State::HOMING};
  int glyph_{GLYPH_BLANK};
  int flap_{0};
  int offset_{0};
  int position_{0};   // steps since the magnet's edge
  int remaining_{0};  // steps still to go
  int clear_steps_{0};  // steps since the sensor last saw the magnet
  int turn_error_{0};
  int ramp_{0};
  int phase_{0};
  int test_left_{0};
  uint32_t clock_us_{0};
  uint32_t hold_us_{0};
  uint32_t dwell_us_{0};
  uint32_t debounce_{0};
  bool energised_{false};
  bool magnet_{false};
  bool magnet_known_{false};
};

class Counter {
 public:
  Digit &digit(int i) { return this->digits_[i]; }
  const Digit &digit(int i) const { return this->digits_[i]; }

  // Pass every magnet again whenever the number changes. A drum that was knocked
  // or slipped would otherwise stay wrong for months, since one new book only
  // moves one drum by one flap.
  void set_check_on_change(bool check) { this->check_on_change_ = check; }

  // Until there is a number to show, every digit shows the book icon.
  void begin(int stored_value) {
    this->value_ = stored_value < 0 ? -1 : std::min(stored_value, MAX_VALUE);
    this->update_glyphs_();
    this->home();
  }

  // Returns true if the number changed. "Unavailable" arrives as NaN and is
  // ignored, so the last number stays up.
  bool set_value(float value) {
    if (!std::isfinite(value))
      return false;
    const float limited = std::min(std::max(value, 0.0f), static_cast<float>(MAX_VALUE));
    const int whole = static_cast<int>(std::lround(limited));
    if (whole == this->value_)
      return false;
    this->value_ = whole;
    this->update_glyphs_();
    if (this->check_on_change_) {
      for (auto &digit : this->digits_) {
        if (digit.state() != State::HOMING)
          digit.home();
      }
    }
    return true;
  }
  int value() const { return this->value_; }

  void home() {
    for (auto &digit : this->digits_)
      digit.home();
  }
  void start_test() {
    for (auto &digit : this->digits_)
      digit.start_test();
  }
  bool idle() const {
    for (const auto &digit : this->digits_) {
      if (!digit.idle())
        return false;
    }
    return true;
  }
  bool fault() const {
    for (const auto &digit : this->digits_) {
      if (digit.state() == State::FAULT)
        return true;
    }
    return false;
  }

 protected:
  void update_glyphs_() {
    const Glyphs glyphs = this->value_ < 0 ? Glyphs{GLYPH_BOOK, GLYPH_BOOK, GLYPH_BOOK} : glyphs_for(this->value_);
    for (int i = 0; i < DIGITS; i++)
      this->digits_[i].show(glyphs[i]);
  }

  std::array<Digit, DIGITS> digits_{};
  int value_{-1};
  bool check_on_change_{false};
};

}  // namespace split_flap_core
