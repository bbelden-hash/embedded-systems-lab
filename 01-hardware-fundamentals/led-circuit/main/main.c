#include <stdio.h>

#include "gpio_mmio.h"
#include "delays.h"

#define GPIO4 4U

void app_main(void) {

    printf("hello from the ESP32-C3!\n");

    printf("initializing GPIO4 ...\n");
    gpio_mmio_config_output(GPIO4);
    gpio_mmio_clear(GPIO4);

    /*
    experiment #1:
        a finite blink sequence with a software delay and cycle counter
    */
    int est_of_flashes = 0;
    while (1) {
        gpio_mmio_set(GPIO4);
        software_delay(1000000U);

        gpio_mmio_clear(GPIO4);
        software_delay(1000000U);

        if (est_of_flashes == 100) {
            break;
        }

        est_of_flashes++;
    }
    
}