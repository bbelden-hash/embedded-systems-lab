#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include "led.h"
#include "led_patterns.h"

// the pins the application wants to control on the microcontroller
#define GPIO4 4U
#define GPIO5 5U
#define GPIO6 6U
#define GPIO7 7U

static const uint32_t led_pins[] = {GPIO4, GPIO5, GPIO6, GPIO7};
#define NUM_PINS (sizeof(led_pins) / sizeof(led_pins[0]))

// for independent blinking timing intervals in corresponse to software ticks logic -- subject to change
/* software ticks logic:
    checking each LED's timing condition
    performing any necessary MMIO writes
    executing the software delay
    advancing the tick counter

    each software tick consumes many CPU clock cycles
*/
static const uint32_t led_intervals[] = {1U, 2U, 3U, 4U};

void app_main(void) {

    printf("hello from the ESP32-C3!\n");
    printf("\n");

    for (size_t i = 0; i < NUM_PINS; i++) {
        led_init(led_pins[i]);
    }
    printf("\n");

    led_write_mask_play(led_pins, NUM_PINS);
    printf("\n");

    led_mask_play(led_pins, NUM_PINS);
    printf("\n");

    led_toggle_play(led_pins, NUM_PINS);
    printf("\n");

    printf("starting synchronized LED blink\n");
    synchronized_blink(led_pins, NUM_PINS);
    printf("starting sequential LED blink\n");
    sequential_blink(led_pins, NUM_PINS);
    printf("starting bidirectional LED blink\n");
    bidirectional_blink(led_pins, NUM_PINS);
    printf("starting independent state array LED blink\n");
    independent_blink(led_pins, led_intervals, NUM_PINS);
    printf("starting independent math calculated LED blink\n");
    independent_blink_calculated(led_pins, led_intervals, NUM_PINS);
}
