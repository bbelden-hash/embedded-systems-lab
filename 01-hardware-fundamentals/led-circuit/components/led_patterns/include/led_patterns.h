#ifndef LED_PATTERNS_H
#define LED_PATTERNS_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

void synchronized_blink(const uint32_t *pins, size_t num_pins);
void sequential_blink(const uint32_t *pins, size_t num_pins);
void bidirectional_blink(const uint32_t *pins, size_t num_pins);
void independent_blink(const uint32_t *pins, const uint32_t *intervals, size_t num_pins);
void independent_blink_calculated(const uint32_t *pins, const uint32_t *intervals, size_t num_pins);
void led_toggle_play(const uint32_t *pins, size_t num_pins);
void led_mask_play(const uint32_t *pins, size_t num_pins);
void led_write_mask_play(const uint32_t *pins, size_t num_pins);

#endif
