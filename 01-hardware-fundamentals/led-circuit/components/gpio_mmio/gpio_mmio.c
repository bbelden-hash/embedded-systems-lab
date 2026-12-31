#include "gpio_mmio.h"

/*
    ESP32-C3 Technical Reference Manual, Chapter 3 
    GPIO peripheral occupies the address range 0x60004000 through 0x60004FFF

    Chapter 5 defines the offsets of the individual GPIO registers 
    GPIO_OUT_REG - offset 0x0004, absolute address 0x60004004
    GPIO_OUT_W1TS_REG - offset 0x0008, absolute address 0x60004008
    GPIO_OUT_W1TC_REG - offset 0x000C, absolute address 0x6000400C
    ...
*/

// which pins the driver supports
#define GPIO_SUPPORTED_PINS ((1U << 4U) | \
                             (1U << 5U) | \
                             (1U << 6U) | \
                             (1U << 7U))

#define GPIO_BASE_ADDR      0x60004000U

#define GPIO_OUT_REG        (GPIO_BASE_ADDR + 0x0004U)
#define GPIO_OUT_W1TS_REG   (GPIO_BASE_ADDR + 0x0008U)
#define GPIO_OUT_W1TC_REG   (GPIO_BASE_ADDR + 0x000CU)

#define GPIO_ENABLE_REG         (GPIO_BASE_ADDR + 0x0020U)
#define GPIO_ENABLE_W1TS_REG    (GPIO_BASE_ADDR + 0x0024U)
#define GPIO_ENABLE_W1TC_REG    (GPIO_BASE_ADDR + 0x0028U)

#define IO_MUX_BASE_ADDR 0x60009000U
#define IO_MUX_GPIO_REG(pin) \
    (IO_MUX_BASE_ADDR + 0x04U + (4U * (pin)))

#define IO_MUX_MCU_SEL_SHIFT 12U
#define IO_MUX_MCU_SEL_MASK  (0x7U << IO_MUX_MCU_SEL_SHIFT) // 0111 0000 0000 0000
#define IO_MUX_GPIO_FUNC 1U // 0000 0000 0000 0001 -- selects the GPIO function

// ESP32-C3 Technical Reference Manual, register 5.17
#define GPIO_FUNC_OUT_SEL_CFG_REG(pin) \
    (GPIO_BASE_ADDR + 0x0554U + (4U * (pin)))
#define GPIO_MATRIX_GPIO_OUT 128U // binary: 0 1000 0000
    #define GPIO_MATRIX_OEN_SEL  (1U << 9U) // sets bit 9: 0000 010 0000 0000
#define GPIO_MATRIX_CFG_MASK 0x7FFU // clears existing config

#define GPIO_PIN_REG(pin) \
    (GPIO_BASE_ADDR + 0x0074U + (4U * (pin)))
#define GPIO_PAD_DRIVER_MASK (1U << 2) // 0000 0000 0000 0100

#define IO_MUX_FUN_WPU (1U << 8U) // pull-up bit: 0000 0001 0000 0000
#define IO_MUX_FUN_WPD (1U << 7U) // pull-down bit: 0000 0000 1000 0000

#define MMIO32(addr) (*(volatile uint32_t *)(addr)) // allows treating a physical register address as a 32-bit volatile

void gpio_mmio_set(uint32_t pin) {
    if (pin >= 22U) {
        return;
    }
    // any nonzero output from the bit operation '&' evaluates to true ...
    if (!(GPIO_SUPPORTED_PINS & (1U << pin))) {
        return;
    }

    MMIO32(GPIO_OUT_W1TS_REG) = (1U << pin);

    /* debug */
    // printf("GPIO_OUT_REG: 0x%08" PRIX32 "\n", MMIO32(GPIO_OUT_REG));
}

void gpio_mmio_clear(uint32_t pin) {
    if (pin >= 22U) {
        return;
    }
    if (!(GPIO_SUPPORTED_PINS & (1U << pin))) {
        return;
    }

    MMIO32(GPIO_OUT_W1TC_REG) = (1U << pin);
}

uint32_t gpio_mmio_get_output(uint32_t pin) {
    if (pin >= 22U) {
        return 0U;
    }
    if (!(GPIO_SUPPORTED_PINS & (1U << pin))) {
        return 0U;
    }

    uint32_t curr_out_state = MMIO32(GPIO_OUT_REG);

    uint32_t pin_state = (curr_out_state >> pin);
    pin_state = pin_state & 1U;
    return pin_state;
}

/*
    toggle inverts the current output state of a GPIO pin, regardless of its initial state
    -- current state = 0 -> operation = toggle -> new state = 1
    -- current state = 1 -> operation = toggle -> new state = 0

    read-decide-write operation
*/
void gpio_mmio_toggle(uint32_t pin) {
    if (pin >= 22U) {
        return;
    }
    if (!(GPIO_SUPPORTED_PINS & (1U << pin))) {
        return;
    }

    uint32_t curr_pin_state = gpio_mmio_get_output(pin);
    if (curr_pin_state == 1U) {
        gpio_mmio_clear(pin);
    } 
    else {
        gpio_mmio_set(pin);
    }
}

// read-modify-write operation
void gpio_mmio_toggle_xor(uint32_t pin) {
    if (pin >= 22U) {
        return;
    }
    if (!(GPIO_SUPPORTED_PINS & (1U << pin))) {
        return;
    }

    uint32_t gpio_curr_state = MMIO32(GPIO_OUT_REG);
    uint32_t bit_mask = (1U << pin);

    gpio_curr_state = gpio_curr_state ^ bit_mask;
    MMIO32(GPIO_OUT_REG) = gpio_curr_state;
}

// parallel bitmask control
void gpio_mmio_set_mask(uint32_t mask) {
    if ((~(GPIO_SUPPORTED_PINS)) & mask) {
        return;
    }

    MMIO32(GPIO_OUT_W1TS_REG) = mask;
}

void gpio_mmio_clear_mask(uint32_t mask) {
    if ((~(GPIO_SUPPORTED_PINS)) & mask) {
        return;
    }

    MMIO32(GPIO_OUT_W1TC_REG) = mask;
}

// mask: determines which pins we are allowed to modify ...
// value: determines the desired output states of those pins ...
void gpio_mmio_write_mask(uint32_t mask, uint32_t value) {
    if ((~(GPIO_SUPPORTED_PINS)) & mask) {
        return;
    }
    
    uint32_t unselected_bits = (~(mask)) & value;
    value = value ^ unselected_bits;

    uint32_t set_mask = value;
    uint32_t clear_mask = mask & (~set_mask);

    MMIO32(GPIO_OUT_W1TS_REG) = set_mask;
    MMIO32(GPIO_OUT_W1TC_REG) = clear_mask;
}

void gpio_mmio_config_output(uint32_t pin) {
    if (pin >= 22U) {
        return;
    }
    if (!(GPIO_SUPPORTED_PINS & (1U << pin))) {
        return;
    }

    MMIO32(GPIO_ENABLE_W1TC_REG) = (1U << pin);

    // configuring the IO MUX register in correspondence to parameter 'pin' to GPIO
    uint32_t io_reg = MMIO32(IO_MUX_GPIO_REG(pin)); // could be value of last-used or reset value of 0(000) 1011 0000 0000
    uint32_t io_mask = ~(IO_MUX_MCU_SEL_MASK); // 1(000) 1111 1111 1111
    io_reg = io_reg & io_mask;

    uint32_t io_set = (IO_MUX_GPIO_FUNC << IO_MUX_MCU_SEL_SHIFT); // 0(001) 0000 0000 0000
    io_reg = io_reg | io_set;

    uint32_t pull_up = ~(IO_MUX_FUN_WPU); // 1111 1110 1111 1111
    uint32_t pull_down = ~(IO_MUX_FUN_WPD); // 1111 1101 1111 1111
    io_reg = io_reg & (pull_up & pull_down);

    MMIO32(IO_MUX_GPIO_REG(pin)) = io_reg;

    // configure the GPIO matrix -- selects the signal source: GPIO_OUT_REG, UART, SPI, PWM
    // 128(10) is special signal index assigned to software-controlled GPIO output
    uint32_t gpio_mat_reg = MMIO32(GPIO_FUNC_OUT_SEL_CFG_REG(pin));

    // by setting bit 9, GPIO_ENABLE_REG determines whether the pin's output driver is enabled
    uint32_t matrix_mask = ~(GPIO_MATRIX_CFG_MASK);
    gpio_mat_reg = gpio_mat_reg & matrix_mask;
    uint32_t matrix_set = (GPIO_MATRIX_GPIO_OUT | GPIO_MATRIX_OEN_SEL);
    gpio_mat_reg = gpio_mat_reg | matrix_set;
    MMIO32(GPIO_FUNC_OUT_SEL_CFG_REG(pin)) = gpio_mat_reg; // lower 12 bits now contain 0x280

    // how the pin in this implementation drives the circuit, GPIO pin config register
    // push-pull: GPIO# supplies current to LED directly when output is HIGH
    uint32_t gpio_pin_reg = MMIO32(GPIO_PIN_REG(pin));
    uint32_t pad_driver_mask = ~(GPIO_PAD_DRIVER_MASK); // 1111 1111 1111 1011
    gpio_pin_reg = gpio_pin_reg & pad_driver_mask; // clears the PAD_DRIVER bit
    MMIO32(GPIO_PIN_REG(pin)) = gpio_pin_reg;

    gpio_mmio_clear(pin);
    MMIO32(GPIO_ENABLE_W1TS_REG) = (1U << pin);

    /* debug */
    // printf("new IO/MUX register %" PRIu32 ": 0x%08" PRIX32 "\n", pin, io_reg);
    // printf("GPIO_MAT_REG register %" PRIu32 ": 0x%08" PRIX32 "\n", pin, gpio_mat_reg);
    // printf("GPIO_ENABLE_REG: 0x%08" PRIX32 "\n", MMIO32(GPIO_ENABLE_REG));
}

