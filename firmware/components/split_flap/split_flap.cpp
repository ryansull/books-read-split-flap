#include "split_flap.h"

#include "esphome/core/log.h"

namespace esphome::split_flap {

using split_flap_core::MotorConfig;
using split_flap_core::State;

static const char *const TAG = "split_flap";

// Far shorter than a step, so that steps land evenly.
static constexpr uint64_t TICK_US = 200;
// Change this if `Stored` changes, so that old data isn't misread.
static constexpr uint32_t STORED_KEY = 0x5F1A9001;

void SplitFlap::setup() {
  for (int i = 0; i < DIGITS; i++) {
    for (auto *pin : this->motor_pins_[i]) {
      pin->setup();
      pin->digital_write(false);
    }
    this->sensor_pins_[i]->setup();

    MotorConfig config;
    config.steps_per_turn = this->steps_per_turn_;
    config.cruise_us = 1000000 / this->speed_;
    config.reverse = this->reverse_[i];
    this->counter_.digit(i).configure(config);
  }

  this->stored_ = global_preferences->make_preference<Stored>(STORED_KEY, true);
  Stored stored{};
  if (!this->stored_.load(&stored))
    stored.value = -1;
  for (int i = 0; i < DIGITS; i++)
    this->counter_.digit(i).set_offset(stored.offsets[i]);

  esp_timer_create_args_t args{};
  args.callback = &SplitFlap::on_timer;
  args.arg = this;
  args.dispatch_method = ESP_TIMER_TASK;
  args.name = "split_flap";
  args.skip_unhandled_events = true;
  const esp_err_t err = esp_timer_create(&args, &this->timer_);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Could not create the step timer: %s", esp_err_to_name(err));
    this->mark_failed();
    return;
  }

  this->counter_.begin(stored.value);
  this->start_timer_();
}

void SplitFlap::loop() {
  if (!this->running_)
    return;
  bool idle;
  State states[DIGITS];
  int errors[DIGITS];
  {
    LockGuard lock(this->mutex_);
    idle = this->counter_.idle();
    for (int i = 0; i < DIGITS; i++) {
      states[i] = this->counter_.digit(i).state();
      errors[i] = this->counter_.digit(i).last_turn_error();
    }
  }
  for (int i = 0; i < DIGITS; i++) {
    if (states[i] == this->reported_[i])
      continue;
    this->reported_[i] = states[i];
    if (states[i] == State::FAULT) {
      ESP_LOGE(TAG, "Digit %d: no magnet found in 1.5 turns, so its motor is stopped", i + 1);
    } else if (states[i] == State::READY) {
      ESP_LOGI(TAG, "Digit %d: found home", i + 1);
    }
  }
  if (idle) {
    this->stop_timer_();
    ESP_LOGD(TAG, "Stopped. Last turn was off by %d, %d, %d half-steps", errors[0], errors[1], errors[2]);
  }
}

void SplitFlap::dump_config() {
  ESP_LOGCONFIG(TAG,
                "Split-flap counter:\n"
                "  Speed: %u half-steps/s\n"
                "  Steps per turn: %.4f",
                (unsigned) this->speed_, this->steps_per_turn_);
  for (int i = 0; i < DIGITS; i++) {
    ESP_LOGCONFIG(TAG, "  Digit %d: offset %d, reverse %s", i + 1, this->get_offset(i), YESNO(this->reverse_[i]));
    for (auto *pin : this->motor_pins_[i])
      LOG_PIN("    Motor pin: ", pin);
    LOG_PIN("    Sensor pin: ", this->sensor_pins_[i]);
  }
}

void SplitFlap::on_safe_shutdown() {
  // Don't leave a coil energised through a restart or an update.
  this->stop_timer_();
  LockGuard lock(this->mutex_);
  for (int i = 0; i < DIGITS; i++)
    this->write_coils_(i, 0);
}

void SplitFlap::set_value(float value) {
  if (this->is_failed())
    return;
  bool changed;
  int now;
  {
    LockGuard lock(this->mutex_);
    changed = this->counter_.set_value(value);
    now = this->counter_.value();
  }
  if (!changed)
    return;
  ESP_LOGI(TAG, "Showing %d", now);
  this->save_();
  this->start_timer_();
}

int SplitFlap::get_value() {
  LockGuard lock(this->mutex_);
  return this->counter_.value();
}

void SplitFlap::set_offset(int digit, float offset) {
  if (this->is_failed() || !std::isfinite(offset))
    return;
  {
    LockGuard lock(this->mutex_);
    this->counter_.digit(digit).set_offset(static_cast<int>(std::lround(offset)));
  }
  this->save_();
  this->start_timer_();
}

int SplitFlap::get_offset(int digit) {
  LockGuard lock(this->mutex_);
  return this->counter_.digit(digit).offset();
}

void SplitFlap::home() {
  if (this->is_failed())
    return;
  {
    LockGuard lock(this->mutex_);
    this->counter_.home();
  }
  this->start_timer_();
}

void SplitFlap::start_test() {
  if (this->is_failed())
    return;
  {
    LockGuard lock(this->mutex_);
    this->counter_.start_test();
  }
  this->start_timer_();
}

bool SplitFlap::has_fault() {
  LockGuard lock(this->mutex_);
  return this->is_failed() || this->counter_.fault();
}

void SplitFlap::save_() {
  Stored stored{};
  {
    LockGuard lock(this->mutex_);
    stored.value = this->counter_.value();
    for (int i = 0; i < DIGITS; i++)
      stored.offsets[i] = this->counter_.digit(i).offset();
  }
  this->stored_.save(&stored);
}

void SplitFlap::start_timer_() {
  if (this->running_)
    return;
  this->last_tick_us_ = esp_timer_get_time();
  const esp_err_t err = esp_timer_start_periodic(this->timer_, TICK_US);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Could not start the step timer: %s", esp_err_to_name(err));
    return;
  }
  this->running_ = true;
}

void SplitFlap::stop_timer_() {
  if (!this->running_)
    return;
  esp_timer_stop(this->timer_);
  this->running_ = false;
}

void SplitFlap::on_timer(void *arg) { static_cast<SplitFlap *>(arg)->tick_(); }

void SplitFlap::tick_() {
  LockGuard lock(this->mutex_);
  const int64_t now = esp_timer_get_time();
  const auto elapsed = static_cast<uint32_t>(now - this->last_tick_us_);
  this->last_tick_us_ = now;
  for (int i = 0; i < DIGITS; i++) {
    const uint8_t coils = this->counter_.digit(i).tick(elapsed, this->sensor_pins_[i]->digital_read());
    if (coils != this->coils_[i])
      this->write_coils_(i, coils);
  }
}

void SplitFlap::write_coils_(int digit, uint8_t coils) {
  this->coils_[digit] = coils;
  for (int coil = 0; coil < 4; coil++)
    this->motor_pins_[digit][coil]->digital_write(coils >> coil & 1);
}

}  // namespace esphome::split_flap
