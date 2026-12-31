#ifndef LED_H
#define LED_H

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

void led_init(uint32_t pin);
void led_on(uint32_t pin);
void led_off(uint32_t pin);
void led_flip(uint32_t pin);
uint32_t led_state(uint32_t pin);
void mask_led_on(uint32_t mask);
void mask_led_off(uint32_t mask);
void multiple_led_flips(uint32_t mask, uint32_t value);

#endif