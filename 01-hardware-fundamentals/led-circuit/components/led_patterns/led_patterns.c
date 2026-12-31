#include "led_patterns.h"
#include "led.h"
#include "delays.h"

// variable-length arrays consume a runtime-dependent amount of stack memory -- prefer predictable memory usage
#define MAX_LEDS 8U

void synchronized_blink(const uint32_t *pins, size_t num_pins) {
    int blink_count = 0;

    while (1) {
        for (size_t i = 0; i < num_pins; i++) {
            led_on(pins[i]);
        }
        software_delay(1000000U);

        for (size_t i = 0; i < num_pins; i++) {
            led_off(pins[i]);
        }
        software_delay(1000000U);

        blink_count++;
        if (blink_count == 150) {
            break;
        }
    }
}

void sequential_blink(const uint32_t *pins, size_t num_pins) {
    uint32_t step_count = 0U;

    while (step_count < 150U) {
        uint32_t pin = pins[step_count % num_pins];

        led_on(pin);
        software_delay(3000000U);
        led_off(pin);

        step_count++;
    }
}

// two-state finite state machine
void bidirectional_blink(const uint32_t *pins, size_t num_pins) {
    size_t index = 0U;
    bool forward = true;
    uint32_t step_count = 0U;

    while (step_count < 150U) {
        led_on(pins[index]);
        software_delay(3000000U);
        led_off(pins[index]);

        if (index == num_pins - 1U) {
            forward = false;
        }
        else if (index == 0) {
            forward = true;
        }

        if (forward) {
            index++;
        }
        else {
            // backward
            index--;
        }

        step_count++;
    }
}

void independent_blink(const uint32_t *pins, const uint32_t *intervals, size_t num_pins) {
    // led_on == true, led_off == false
    bool led_states[MAX_LEDS] = {false};
    uint32_t tick = 0U;

    // ensures all supplied intervals != 0, prevents modulo-by-zero operation
    for (size_t i = 0; i < num_pins; i++) {
        if (intervals[i] == 0U) {
            return;
        }
    }
    // ensures all LED's are OFF before scheduling -- software state matches the GPIO output state
    for (size_t i = 0; i < num_pins; i++) {
        led_off(pins[i]);
    }

    while (tick < 150U) {
        software_delay(2000000U);
        tick++;

        for (size_t i = 0; i < num_pins; i++) {
            if (tick % intervals[i] == 0U) {
                // if a LED's toggle interval has been reached -- change its state by inverting from current state
                led_states[i] = !led_states[i];

                if (led_states[i]) {
                    led_on(pins[i]);
                } 
                else {
                    led_off(pins[i]);
                }
            }
        }
    }

    for (size_t i = 0; i < num_pins; i++) {
        led_off(pins[i]);
    }

    /*
    hardware efficiency comparison:
                                    original        optimized (independent)
        GPIO4 reg writes              150                    150
        GPIO5 reg writes              150                     75
        GPIO6 reg writes              150                     50
        GPIO7 reg writes              150                     37
        Total MMIO writes             600                    312
    
    48% reduction in MMIO writes -- while preserving same intended blink sequence (GPIO4, GPIO5, GPIO6, GPIO7)
    */
}

// implemented for comparison purposes ...
void independent_blink_calculated(const uint32_t *pins, const uint32_t *intervals, size_t num_pins) {
    uint32_t tick = 0U;

    // ensures all supplied intervals != 0, prevents modulo-by-zero operation
    for (size_t i = 0; i < num_pins; i++) {
        if (intervals[i] == 0U) {
            return;
        }
    }
    // ensures all LED's are OFF before scheduling -- software state matches the GPIO output state
    for (size_t i = 0; i < num_pins; i++) {
        led_off(pins[i]);
    }

    while (tick < 150U) {
        software_delay(2000000U);
        tick++;

        for (size_t i = 0; i < num_pins; i++) {
            if (tick % intervals[i] == 0U) {
                bool state = ((tick / intervals[i]) % 2U) != 0U;

                if (state) {
                    led_on(pins[i]);
                } 
                else {
                    led_off(pins[i]);
                }
            }
        }
    }

    for (size_t i = 0; i < num_pins; i++) {
        led_off(pins[i]);
    }
}

void led_toggle_play(const uint32_t *pins, size_t num_pins) {

    for (size_t i = 0; i < num_pins; i++) {
        if (i % 2 == 0) {
            led_on(pins[i]);
        }
        else {
            led_off(pins[i]);
        }
    }

    for (size_t i = 0; i < num_pins; i++) {
        uint32_t curr_state = led_state(pins[i]);
        printf("GPIO%" PRIu32 "=%" PRIu32 " ", pins[i], curr_state);
    }
    printf("\n");
    software_delay(50000000U);
    
    for (size_t i = 0; i < num_pins; i++) {
        led_flip(pins[i]);
        printf("GPIO%" PRIu32 "=%" PRIu32 " ", pins[i], led_state(pins[i]));
    }
    printf("\n");
    software_delay(50000000U);

    for (size_t i = 0; i < num_pins; i++) {
        led_flip(pins[i]);
        printf("GPIO%" PRIu32 "=%" PRIu32 " ", pins[i], led_state(pins[i]));
    }
    printf("\n");
    software_delay(50000000U);

    // toggle(toggle(x)) = x
}

void led_mask_play(const uint32_t *pins, size_t num_pins) {

    uint32_t mask1 = 0x50U;
    uint32_t mask2 = 0x20U;
    uint32_t mask3 = 0x81U;
    uint32_t mask4 = 0x80U;

    mask_led_on(mask1);
    for (size_t i = 0; i < num_pins; i++) {
        uint32_t curr_state = led_state(pins[i]);
        printf("GPIO%" PRIu32 "=%" PRIu32 " ", pins[i], curr_state);
    }
    printf("\n");
    software_delay(50000000U);

    mask_led_on(mask2);
    for (size_t i = 0; i < num_pins; i++) {
        uint32_t curr_state = led_state(pins[i]);
        printf("GPIO%" PRIu32 "=%" PRIu32 " ", pins[i], curr_state);
    }
    printf("\n");
    software_delay(50000000U);

    mask_led_on(mask3);
    for (size_t i = 0; i < num_pins; i++) {
        uint32_t curr_state = led_state(pins[i]);
        printf("GPIO%" PRIu32 "=%" PRIu32 " ", pins[i], curr_state);
    }
    printf("\n");
    software_delay(50000000U);

    mask_led_on(mask4);
    for (size_t i = 0; i < num_pins; i++) {
        uint32_t curr_state = led_state(pins[i]);
        printf("GPIO%" PRIu32 "=%" PRIu32 " ", pins[i], curr_state);
    }
    printf("\n");
    software_delay(50000000U);

    mask_led_off(0xF0U);
    software_delay(50000000U);
}

void led_write_mask_play(const uint32_t *pins, size_t num_pins) {

    uint32_t mask1 = 0xF0;
    uint32_t value1 = 0xC0;
    multiple_led_flips(mask1, value1);
    for (size_t i = 0; i < num_pins; i++) {
        uint32_t curr_state = led_state(pins[i]);
        printf("GPIO%" PRIu32 "=%" PRIu32 " ", pins[i], curr_state);
    }
    printf("\n");
    software_delay(50000000U);

    uint32_t mask2 = 0xF0;
    uint32_t value2 = 0x50;
    multiple_led_flips(mask2, value2);
    for (size_t i = 0; i < num_pins; i++) {
        uint32_t curr_state = led_state(pins[i]);
        printf("GPIO%" PRIu32 "=%" PRIu32 " ", pins[i], curr_state);
    }
    printf("\n");
    software_delay(50000000U);

    uint32_t mask3 = 0x30;
    uint32_t value3 = 0xA0;
    multiple_led_flips(mask3, value3);
    for (size_t i = 0; i < num_pins; i++) {
        uint32_t curr_state = led_state(pins[i]);
        printf("GPIO%" PRIu32 "=%" PRIu32 " ", pins[i], curr_state);
    }
    printf("\n");
    software_delay(50000000U);

    uint32_t mask4 = 0x81;
    uint32_t value4 = 0x80;
    multiple_led_flips(mask4, value4);
    for (size_t i = 0; i < num_pins; i++) {
        uint32_t curr_state = led_state(pins[i]);
        printf("GPIO%" PRIu32 "=%" PRIu32 " ", pins[i], curr_state);
    }
    printf("\n");
    software_delay(50000000U);

    mask_led_off(0xF0U);
    software_delay(50000000U);
}