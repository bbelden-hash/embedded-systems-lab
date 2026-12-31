#ifndef GPIO_MMIO_H
#define GPIO_MMIO_H

#include<stdio.h>
#include <stdint.h>
#include <inttypes.h>

void gpio_mmio_config_output(uint32_t pin); // configures a GPIO pin as a digital output
void gpio_mmio_set(uint32_t pin);   // drive the configured pin high
void gpio_mmio_clear(uint32_t pin); // drive the configured pin low
uint32_t gpio_mmio_get_output(uint32_t pin); // returns -- 1U: 'pin' output latch set, 0U: 'pin' output latch clear
void gpio_mmio_toggle(uint32_t pin);
void gpio_mmio_toggle_xor(uint32_t pin);
void gpio_mmio_set_mask(uint32_t mask);
void gpio_mmio_clear_mask(uint32_t mask);
void gpio_mmio_write_mask(uint32_t mask, uint32_t value);

#endif
