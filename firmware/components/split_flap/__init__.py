"""ESPHome component for a three-digit split-flap counter.

The counting and homing logic is in core.h. This file only describes the
settings that the YAML accepts.
"""

from esphome import pins
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID

DIGITS = 3

CONF_CHECK_ON_CHANGE = "check_on_change"
CONF_DIGITS = "digits"
CONF_MOTOR_PINS = "motor_pins"
CONF_SENSOR_PIN = "sensor_pin"
CONF_REVERSE = "reverse"
CONF_SPEED = "speed"
CONF_STEPS_PER_TURN = "steps_per_turn"

split_flap_ns = cg.esphome_ns.namespace("split_flap")
SplitFlap = split_flap_ns.class_("SplitFlap", cg.Component)

DIGIT_SCHEMA = cv.Schema(
    {
        # In order: IN1, IN2, IN3, IN4 on the ULN2003 board.
        cv.Required(CONF_MOTOR_PINS): cv.All(
            [pins.internal_gpio_output_pin_schema], cv.Length(min=4, max=4)
        ),
        # Must read ON while the magnet is at the sensor. Add `inverted: true` to
        # the pin if the module works the other way round.
        cv.Required(CONF_SENSOR_PIN): pins.internal_gpio_input_pin_schema,
        cv.Optional(CONF_REVERSE, default=False): cv.boolean,
    }
)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(SplitFlap),
            # Left to right: hundreds, tens, units.
            cv.Required(CONF_DIGITS): cv.All(
                [DIGIT_SCHEMA], cv.Length(min=DIGITS, max=DIGITS)
            ),
            # Turn every drum past its magnet when the number changes, so that a
            # slipped drum can't stay wrong. Set to false to move only the flaps
            # that change.
            cv.Optional(CONF_CHECK_ON_CHANGE, default=True): cv.boolean,
            # Half-steps per second. A flap needs about 0.26 s to fall, and at 650
            # the next one arrives just then. Faster and flaps would pile up.
            cv.Optional(CONF_SPEED, default=600): cv.int_range(min=100, max=650),
            cv.Optional(CONF_STEPS_PER_TURN, default=4075.7728): cv.float_range(
                min=4000, max=4200
            ),
        }
    ).extend(cv.COMPONENT_SCHEMA),
    cv.only_on_esp32,
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_check_on_change(config[CONF_CHECK_ON_CHANGE]))
    cg.add(var.set_speed(config[CONF_SPEED]))
    cg.add(var.set_steps_per_turn(config[CONF_STEPS_PER_TURN]))
    for index, digit in enumerate(config[CONF_DIGITS]):
        for coil, pin_config in enumerate(digit[CONF_MOTOR_PINS]):
            pin = await cg.gpio_pin_expression(pin_config)
            cg.add(var.set_motor_pin(index, coil, pin))
        pin = await cg.gpio_pin_expression(digit[CONF_SENSOR_PIN])
        cg.add(var.set_sensor_pin(index, pin))
        cg.add(var.set_reverse(index, digit[CONF_REVERSE]))
