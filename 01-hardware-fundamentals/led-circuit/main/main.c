#include <stdio.h>

#include "../components/gpio_mmio/include/gpio_mmio.h"

#define GPIO4 4U

void app_main(void) {

    printf("hello from the ESP32-C3!\n");

    printf("initializing GPIO4 ...\n");
    gpio_mmio_config_output(GPIO4);
    gpio_mmio_clear(GPIO4);
}