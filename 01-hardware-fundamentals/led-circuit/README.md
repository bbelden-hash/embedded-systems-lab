# LED Circuit

Part of `01-hardware-fundamentals` in the Embedded Systems Lab. This project explores GPIO output control on the ESP32-C3 using direct memory-mapped register access rather than ESP-IDF GPIO driver APIs.

## Objectives

- Understand LED circuits, current-limiting resistors, and GPIO output states.
- Configure GPIO pins through IO MUX and GPIO peripheral registers.
- Implement register-level GPIO operations using C and `volatile` MMIO.
- Explore bit manipulation, read-modify-write hazards, and write-one-to-set/clear registers.
- Implement LED patterns using software delays.

## Hardware

- ESP32-C3 development board
- 4 LEDs
- 4 × 330 Ω resistors
- Breadboard and jumper wires
- Digital multimeter

| GPIO | LED | Binary counter bit |
| --- | --- | --- |
| GPIO4 | LED 1 | Bit 0 (LSB) |
| GPIO5 | LED 2 | Bit 1 |
| GPIO6 | LED 3 | Bit 2 |
| GPIO7 | LED 4 | Bit 3 (MSB) |

Each LED is active-high and connected in series with a 330 Ω resistor between its GPIO pin and ground.

## Electrical Schematics

### Single LED Circuit

<img src="images/led1_electrical_schematic.png" alt="LED1" width="500">

### Four-LED Circuit

<img src="images/LED4.png" alt="LED4" width="500">  

## Firmware Structure

```text
led-circuit/
├── components/
│   ├── gpio_mmio/      # Register-level GPIO driver
│   ├── delays/         # Software busy-wait delays
│   ├── led/            # LED abstraction
│   └── led_patterns/   # LED patterns and experiments
├── main/               # Application entry point
├── CMakeLists.txt
└── README.md
```

## Implemented Features

- [x] GPIO output configuration
- [x] Individual pin set, clear, and output latch read
- [x] Conditional and XOR-based toggling
- [x] Multi-pin set and clear using bitmasks
- [x] Synchronized, sequential, bidirectional, and independent blinking
- [x] Masked output assignment implementation
- [ ] Hardware verification of masked output assignment
- [ ] Four-bit binary LED counter

## Build and Flash

Developed using ESP-IDF v5.5.4 and the RISC-V GCC toolchain on Ubuntu 24.04 LTS.

From the `led-circuit` directory, with the ESP-IDF environment activated:

```bash
idf.py set-target esp32c3
idf.py build
idf.py -p /dev/ttyACM0 flash monitor
```

The project uses ESP-IDF for startup, building, and flashing, while GPIO control is implemented directly through hardware registers. Software busy-wait delays are intentional for this learning stage; the idle-task watchdog was temporarily disabled during these experiments.

## Key Takeaways

- GPIO peripherals retain output state independently of CPU execution.
- `volatile` enables observable MMIO accesses but does not provide synchronization.
- W1TS and W1TC registers allow selected output bits to be modified without a software read-modify-write sequence.
- A masked assignment using two register writes is not a single atomic operation.

## Next Project

`01-hardware-fundamentals/button-input` — GPIO input, pull resistors, polling, and button debouncing.
