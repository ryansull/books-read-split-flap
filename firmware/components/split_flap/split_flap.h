#pragma once

#include "esphome/core/component.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/core/preferences.h"

#include <esp_timer.h>

#include "core.h"

namespace esphome::split_flap {

using split_flap_core::DIGITS;

// Connects the logic in core.h to real pins, a hardware timer and flash.
//
// Digits are numbered 0-2 from the left. Everything public runs on ESPHome's
// main loop; the motors are stepped from the timer's own task, so the two share
// `counter_` under a mutex.
class SplitFlap : public Component {
 public:
  void setup() override;
  void loop() override;
  void dump_config() override;
  void on_safe_shutdown() override;
  float get_setup_priority() const override { return setup_priority::HARDWARE; }

  void set_speed(uint32_t half_steps_per_second) { this->speed_ = half_steps_per_second; }
  void set_check_on_change(bool check) { this->counter_.set_check_on_change(check); }
  void set_steps_per_turn(double steps) { this->steps_per_turn_ = steps; }
  void set_motor_pin(int digit, int coil, InternalGPIOPin *pin) { this->motor_pins_[digit][coil] = pin; }
  void set_sensor_pin(int digit, InternalGPIOPin *pin) { this->sensor_pins_[digit] = pin; }
  void set_reverse(int digit, bool reverse) { this->reverse_[digit] = reverse; }

  // NaN, which is how "unavailable" arrives, leaves the display as it is.
  void set_value(float value);
  int get_value();  // -1 until the first number arrives
  void set_offset(int digit, float offset);
  int get_offset(int digit);
  void home();
  void start_test();
  bool has_fault();
  bool is_moving() const { return this->running_; }
  // What the sensor sees now, for setting its trimmer.
  bool magnet_seen(int digit) { return this->sensor_pins_[digit]->digital_read(); }

 protected:
  struct Stored {
    int32_t value;
    int32_t offsets[DIGITS];
  };

  static void on_timer(void *arg);
  void tick_();
  void write_coils_(int digit, uint8_t coils);
  void start_timer_();
  void stop_timer_();
  void save_();

  InternalGPIOPin *motor_pins_[DIGITS][4]{};
  InternalGPIOPin *sensor_pins_[DIGITS]{};
  bool reverse_[DIGITS]{};
  uint32_t speed_{650};
  double steps_per_turn_{4075.7728};

  Mutex mutex_;
  split_flap_core::Counter counter_;
  uint8_t coils_[DIGITS]{};
  int64_t last_tick_us_{0};
  esp_timer_handle_t timer_{nullptr};
  bool running_{false};
  split_flap_core::State reported_[DIGITS]{};
  ESPPreferenceObject stored_;
};

}  // namespace esphome::split_flap
