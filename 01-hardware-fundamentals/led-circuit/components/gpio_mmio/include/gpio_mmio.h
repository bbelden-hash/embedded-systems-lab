#ifndef GPIO_MMIO_H
#define GPIO_MMIO_H

#include<stdio.h>
#include <stdint.h>
#include <inttypes.h>

void gpio_mmio_config_output(uint32_t pin); // configures a GPIO pin as a digital output
void gpio_mmio_set(uint32_t pin);   // drive the configured pin high
void gpio_mmio_clear(uint32_t pin); // drive the configured pin low

#endif