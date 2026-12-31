#include "led.h"
#include "gpio_mmio.h"

// initiliazation and initial output state
void led_init(uint32_t pin) {

    printf("initializing GPIO%" PRIu32 "...\n", pin);
    gpio_mmio_config_output(pin);
    gpio_mmio_clear(pin);
}

// sets the GPIO HIGH
void led_on(uint32_t pin) {

    gpio_mmio_set(pin);
}

// sets multiple GPIO HIGH at the same time rather than extremely fast sequentially ...
void mask_led_on(uint32_t mask) {

    gpio_mmio_set_mask(mask);
}

// clears the GPIO LOW
void led_off(uint32_t pin) {

    gpio_mmio_clear(pin);
}

void mask_led_off(uint32_t mask) {

    gpio_mmio_clear_mask(mask);
}

// inverts the current LED state -- if on -> off, if off -> on
void led_flip(uint32_t pin) {

    gpio_mmio_toggle(pin);
}

uint32_t led_state(uint32_t pin) {

    uint32_t state = gpio_mmio_get_output(pin);
    return state;
}

void multiple_led_flips(uint32_t mask, uint32_t value) {

    gpio_mmio_write_mask(mask, value);
}