# 01

## Directory layout:
```text
01-hardware-fundamentals/
├── binary-counter/
├── button-input/
├── led-circuit/
    └── CMakeLists.txt
    └── main/
        └── CMakeLists.txt
        └── main.c
    └── led1_electrical_schematic.drawio
    └── images/
        └── led1_electrical_schematic.png
    └── README.md
├── README.md
```

### The microcontroller:
Initial development board --  
ESP32-C3 SuperMini (HW-466AB):  
(~22.5 x 18 mm)  
Processor: Espressif 32-bit single-core RISC-V up to 160 MHz  
Memory: 400 KB SRAM, 384 KB ROM, 4 MB flash  
Wireless: 2.4 GHz Wi-Fi and Bluetooth 5 (LE)  
I/O & Interfaces: 16 GPIO pins (3.3V logic)  
Power: 5V via USB-C  


Why did I decide to start with the ESP32-C3 SuperMini?  
The ESP32-C3 uses a 32-bit RISC-V processor, which connects directly to the computer architecture and RISC-V work I already have a solid grasp of.  

I will use the ESP32-C3 SuperMini to: learn GPIO, memory-mapped registers, bitwise operations, ```volatile```, interrupts, and timers.  
Eventually I will compare different CPU architectures and how different architectures interact with similar microcontroller peripherals.  

ESP32-C3 SuperMini pins:  
LEFT SIDE  
5V - power connection associated with the USB 5-volt supply.  
G (Ground) - acts as the 0 V common electrical reference point for circuit, current flows from a positive voltage pin through component and returns to G to complete the loop.  
3.3V - board's 3.3-volt power connection.  
4, 3, 2, 1, 0 - GPIO pins, connections to the processor's general-purpose input/output system, configure as inputs or outputs.  
RIGHT SIDE  
5, 6, 7, 8, 9, 10, 20, 21 - GPIO pins  

Reference: Espressif's ESP32-C3 Technical Reference Manual (TRM)  
<https://documentation.espressif.com/esp32-c3_technical_reference_manual_en.pdf>

TRM gives the peripheral base address in Chapter 3, Section 3.3.5.1.  
Table 3.3-3 Relevant Portion:
```text
Peripheral              Starting address        Ending address
UART Controller 0       0x60000000              0x60000FFF
SPI Controller 1        0x60002000              0x60002FFF
SPI Controller 0        0x60003000              0x60003FFF
GPIO                    0x60004000              0x60004FFF
IO MUX                  0x60009000              0x60009FFF
```
Peripheral Programming = changing one bit while preserving other bits!

C will be the main programming language used here ...  
The ESP32-C3 has the 32-bit RISC-V CPU. When C accesses a memory-mapped register, the compiler translates the access into machine instructions.  
At a conceptual level:  
```text
C source:
    GPIO_REGISTER = (1u << 4);
                |
(Compiler translates C into machine instructions)
RISC-V instruction concept:
    sw -- store a 32-bit value to memory
                |
(CPU issues a memory write)
ESP32-C3 peripheral hardware:
    GPIO reg receives the write and changes its corresponding hardware state.
```

#### Two ways to manipulate GPIO registers
- ```GPIO_OUT_REG```: represents the current output values of GPIO pins.
- ```GPIO_OUT_W1TS_REG```: writing a 1 to a bit sets that output bit without affecting the other bits.  
Ex:  
Output register currently contains: ```00000000 00000000 00000000 00000001```  
This means GPIO0 is HIGH.  
Want to set GPIO4 HIGH while leaving GPIO0 unchanged?  
Writing ```0x10``` to ```GPIO_OUT_W1TS_REG``` produces the equivalent result: ```00000000 00000000 00000000 00010001```  
From above -- GPIO0 remains HIGH, and GPIO4 becomes HIGH.  
This is a note on usefulness -- user doesn't need to read the entire output register, modify one bit, and write the whole value back.  

#### GPIO direction and pin configuration
A GPIO pin must be configured as an output before use to drive an external circuit ...  
Output value: Should the pin be HIGH or LOW?  
Output enable: Is the pin configured to actively drive its output? 

What does it mean when it is stated value versus enable? -- GPIO4  
One can configure its output value to HIGH, but if GPIO4 output driver is disabled, it will not actively drive the pin HIGH.  
```text
Output value register
Controls the intended output state.
1 = HIGH
0 = LOW
Output enable register
Controls whether the GPIO output driver is enabled.
1 = Output enabled
0 = Output disabled

Both configured correctly
Output value = 1
Output enable = 1
GPIO4 actively drives HIGH
```
A GPIO pin can operate in different modes ...  
Mode - Input, Purpose - Read an external signal  
Mode - Output, Purpose - Drive an external signal  
```GPIO_ENABLE_REG``` - register controls with GPIO output drivers are enabled.  
```GPIO_ENABLE_W1TS_REG``` = ```(1u << 4)```; - enables the output driver for GPIO4  
```GPIO_ENABLE_W1TC_REG``` = ```(1u << 4)```; - disables the output driver for GPIO4.  

GPIO matrix: routes internal peripheral signals.  
IO MUX: selects the pin's function and electrical configuration.  
#### Pins on the ESP32-C3 SuperMini board:
* GPIO2, GPIO8, and GPIO9 are strapping pins. Their electrical levels during startup can affect boot configuration.  
* GPIO12--GPIO17 are generally reserved for flash connections.  
* GPIO18 and GPIO19 are used for USB-JTAG by default.  
* GPIO4--GPIO7 have JTAG-related alternate functions.  

### Initial breadboard:
providing electrical connections without requiring soldering ...  
Bojack 830 tie-point  
NOTES:  
Underneath the plastic housing are conductive metal clips. These clips serve two purposes:  
- Physically grip component leads and jumper wires.  
- Electrically connect components inserted into the same conductive strip.  

Breadboard component (center) area connectivity:
```text
A10 -> E10 Beep
A10 -> B10 Beep
A10 -> A11 No beep
A10 -> F10 No beep
A10 -> J10 No beep 
```
Power rails: distribute supply voltage and ground to multiple components.  
Red (+): Positive supply voltage, such as 3.3V  
Blue (-): Ground (GND)  

Breadboard power rail connectivity:
```text
1. Top and bottom of the left red rail
Beep
2. Top and bottom of the left blue rail
Beep
3. Left red rail to left blue rail
No beep
4. Left red rail to right red rail
No beep
5. Left blue rail to right blue rail
No beep
```
Measuring resistance: Before installing resistors on the breadboard, they were also checked and measured using the Klein Tools MM325.  

For resistors:  
R = ohms  
K = kiloohms (x 1000)  
M = megaohms (x 1000000)  

For testing of the resistor:  
One jumper wire into A10, another jumper wire into A15  
One end of the resistor into B10, the other end of the resistor into B15  
Touch each probe from the multimeter to the ends of the jumper wires  

### Firmware: hardware - software relationship  
There are two distinct computer systems involved in embedded development:  

Host machine: Dell XPS13 running Ubuntu  
Writes, compiles, links and transfers firmware.  
|  
USB -- compiled firmware  
|  
Target machine: ESP32-C3  
Executes the compiled RISC-V instructions and controls hardware.  

In ```02-bare-metal``` I will avoid the ESP-IDF development environment to implement the communication infrastructure myself. This is something I wanted to do/learn. I am very interested.  
For now I will use ESP-IDF for startup, compilation, linking and flashing. Configuration to GPIO3 through direct register manipulation will still happen. I will avoid ```gpio_set_level()```, ```gpio_config()``` and other GPIO driver abstractions.  
This progression will allow me to compare the implementation with the infrastructure provided by ESP-IDF to my custom infrastructure.  

Here, I will not treat ESP-IDF as a black box. We will examine its generated files, assembly, linker maps and build commands so that I have a reference when developing my own infrastructure.  
#### Initial ESP-IDF development environment
```text
Component               Installed version
Host OS                 Ubuntu 24.04.5 LTS
Host architecture       x86-64
Git                     2.43.0
Native GCC              13.3.0
CMake                   3.28.3
Ninja                   1.11.1
Python                  3.12.3
ESP-IDF                 5.5.4
RISC-V GCC              14.2.0
```
NOTE: two distinct C compilers available on the same computer  
```text
Property        Native compiler             Cross-compiler
Executable          gcc                   riscv32-esp-elf-gcc
Runs on            x86-64                      x86-64
Default target     x86-64                      RISC-V
Intended use    Ubuntu programs           Embedded firmware
```

NOTE: The ESP32-C3 has two relevant boot modes:  
SPI boot mode -- Boots firmware stored in flash memory.  
ROM download mode -- Allows the host computer to communicate with the chip's built-in firmware loader. 
To enter ROM download mode:  
Hold BOOT  
Press and release RST  
Release BOOT  

USB interface:  
```text
Component           Value                           Meaning
Bus                 003                             USB bus number
Device              024                             Current USB device number
Vendor ID           303a                            Espressif
Product ID          1001                            ESB Serial/JTAG controller
Description         USB JTAG/serial debug unit      Integrated programming and debugging interface
```
ESP32-C3's integrated USB Serial/JTAG controller provides two capabilities:  
Serial communication: Firmware flashing and receiving diagnostic output.  
JTAG debugging: Setting breakpoints, inspecting registers and memory, and stepping through instructions.  
#### Steps for initial communication, setup between host and target:  
1) source ~/esp/esp-idf/export.sh -- activate the ESP-IDF env  
2) echo $IDF_PATH
   idf.py --version
   riscv32-esp-elf-gcc --version -- verify the env  
3) lsusb (not connected to ESP) -- identify available USB devices   
    Hold BOOT  
    Press and release RST  
    Release BOOT  
4) lsusb (connected to ESP) -- identifying the newly connected device  
5) ls -l /dev/ttyACM* -- locate the Linux device file  
6) lsusb -d 303a:1001 -- examine the USB device tree  
   lsusb -t  
7) groups -- verify user permission ...  
   if current user not a member of the ```dialout``` group  
   sudo usermod -aG dialout "$USER"  
   newgrp dialout -- activating new group membership  
8) python -m esptool version -- verify our firmware communication utility  
   ```esptool``` is Espressif's utility for communicating with the microcontroller's bootloader. It can read chip information, access flash memory and transfer firmware.  

#### Retrieving hardware information without writing firmware or modifying flash memory:  
```text
python -m esptool --chip esp32c3 \
    --port /dev/ttyACM0 \
    --before no_reset \
    --after no_reset \
    --no-stub \
    read_mac

esptool (userspace)
        ↓
Linux system calls
        ↓
/dev/ttyACM0
        ↓
Linux CDC ACM driver
        ↓
USB host controller
        ↓
Physical USB cable
        ↓
ESP32-C3 USB Serial/JTAG peripheral
        ↓
ROM bootloader
        ↓
Chip information

Chip is ESP32-C3 (QFN32) (revision v0.4)
Features: WiFi, BLE, Embedded Flash 4MB (XMC)
Crystal is 40MHz
USB mode: USB-Serial/JTAG
MAC: ac:a7:04:d8:ff:70
Enabling default SPI flash mode...
MAC: ac:a7:04:d8:ff:70
```
This is everything for the development environment and hardware communication setup.  

### Build process:  
```text
        CMakeLists.txt
               │
               ▼
             CMake
               │
               ▼
          build.ninja
               │
               ▼
             Ninja
               │
               ▼
      RISC-V GCC Toolchain
               │
               ▼
         Object files (.o)
               │
               ▼
             Linker
               │
               ▼
        Executable (.elf)
               │
               ▼
      Firmware image (.bin)
```




























