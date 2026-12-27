# 01

## Directory layout:
```text
01-hardware-fundamentals/
├── led-circuit/
        └── analysis/
                └── experiment_1_disassembly.txt
        └── components/
                └── delays/
                        └── include/
                                └── delays.h
                        └── CMakeLists.txt
                        └── delays.c
                └── gpio_mmio/
                        └── include/
                                └── gpio_mmio.h
                        └── CMakeLists.txt
                        └── gpio_mmio.c
                └── led/
                        └── include/
                                └── led.h
                        └── CMakeLists.txt
                        └── led.c
        └── images/
                └── led1_electrical_schematic.png
        └── main/
                └── CMakeLists.txt
                └── main.c
        └── CMakeLists.txt
        └── led1_electrical_schematic.drawio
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

#### ESP32-C3 processor-specific specifications  
```app_main()```  
When power on or reset ESP32-C3, the processor does not immediately begin executing the C code.  
The startup sequence looks as so:  
```text
         Power on / Reset
                │
                ▼
       First-stage bootloader
            (ROM)
                │
                ▼
      Second-stage bootloader
        (Flash memory)
                │
                ▼
       Application startup
                │
                ▼
       C runtime initialization
                │
                ▼
      FreeRTOS initialization
                │
                ▼
       FreeRTOS main task
                │
                ▼
            app_main()
                │
                ▼
            Our code
```
ESP-IDF handles the startup infrastructure and eventually calls the ```app_main()``` function from its main FreeRTOS task.  
A significant amount of software has already executed before the reach to the first line of the actual myself-written application.  

ROM versus flash memory: two distinct types of memory involved in the startup process  
```text
Property                              ROM                           Flash
Non-volatile                          Yes                            Yes
Reprogrammable              No, for the ESP32-C3 mask ROM            Yes
First-stage bootloader             Stored here                        No
Second-stage bootloader                 No                       Stored here
Our compiled firmware                   No                       Stored here
```  
When flashing the ESP32-C3, programming flash memory, not ROM.  

-- ESP32-C3 does not have a terminal screen.  
ESP-IDF provides a ```stdout``` stream routed through the configured console interface -- use a serial monitor on the Dell monitor to observe output.  

#### Selecting the target architecture  
```text
       HOST                         TARGET
    Dell XPS 13                   ESP32-C3
  ┌────────────┐                ┌────────────┐
  │   x86-64   │                │  RV32      │
  │   Ubuntu   │                │  RISC-V    │
  └────────────┘                └────────────┘
        │                             ▲
        │    Firmware compilation     │
        └─────────────────────────────┘
```

Cross-compilation: process of compiling software on one platform to execute on another -- the host compiler runs on the Dell, but generates 32-bit RISC-V machine instructions for the ESP32-C3.  

1) Setting targets:  
        return to project root (led-circuit, binary-counter, button-input)  
        execute: ```idf.py set-target esp32c3```  

The execution command will configure the project for the ESP32-C3 and generate its ```sdkconfig``` configuration file -- it does not flash or program the microcontroller.  
Upon running ```idf.py set-target esp32c3```, the ESP-IDF now knows that the target utility is the ESP32-C3.  
During the process CMake is invoked. This selects Ninja as the build system generator and defines a CMake variable specifying our target chip.  
During the process the cross-compiler, ```riscv32-esp-elf-gcc```, is selected as well. The cross-compiler will not be located inside the application repository or the ESP-IDF framework directory.  
During the process linker scripts are handled.  
During the process the components are discovered  
If configuration is successful:  
```text
-- Configuring done (seconds)
-- Generating done (seconds)
-- Build files have been written to: .../<project_root>/build
```

When the ESP32-C3 is powered on or reset, the CPU begins executing instructions at a predefined address known as the reset vector. This 'reset vector' is located in the chip's ROM.  

-- connection to computer architecture --  
imagine: PC from RISC-V CPU simulator  
Upon reset, the ESP32-C3's processor begins with the PC pointing to its predefined reset entry address.  
From this location, the instruction execution process begins:  
1) Fetch an instruction from ROM  
2) Decode the instruction  
3) Execute the instruction  
4) Continue to the next instruction according to the program's control flow.  

#### Why does Espressif store the first-stage bootloader in immutable ROM?  
Because the first-stage bootloader is stored in immutable ROM, it cannot be overwritten during ordinary firmware updates.  
1) Security  
        The processor has a fixed starting point that cannot be modified by rewriting flash memory.  
        ROM provides a foundation for secure boot, in which the boot process can verify the authenticity of subsequent firmware stages when the security features are appropriately configured.  
2) Reliability and recovery  
        Imagine: flashing new firmware onto the ESP32-C3 and the USB cable becomes disconnected halfway through.  
        Flash memory may now contain an incomplete or corrupted firmware image.  
        But the first-stage bootloader remains intact in ROM, the processor can still execute its initial boot code, and enter download mode to receive replacement firmware.  

#### ESP32-C3 32-bit RISC-V versus Dell XPS13 x86-64  
Consider the C function:  
```text
int add(int a, int b) {
        return a + b;
} 
```  
The representative optimized assembly implementations of that above function:  
```text
Dell -- x86-64                          ESP32-C3 -- RISC-V
add:                                    add:
    lea eax, [rdi+rsi]                      add a0, a0, a1
    ret                                     ret
```
There are many differences between the two assembly instruction sequences:  
- Register names and organization.  
- Available instructions.  
- Instruction encoding.  
- Calling conventions.  
- How function arguments and return values are handled.  
Both instructions perform the same computation, but their binary instruction encodings are different.  

Where the cross-compiler fits:  
```text
                C source code (add.c) 
                        |
        Native GCC          RISC-V cross-compiler
      Runs on x86-64           Runs on x86-64
            |                        |
    x86-64 machine code       RISC-V machine code
```
Both compilers execute on the Dell, but they generate machine code for different target architectures.  
If one were to accidentally place an x86-64 machine instruction at an executable memory address on the ESP32-C3, and its program counter pointed to that address ...  
If supplied x86 machine code instead, the RISC-V decoder would still attempt to interpret the fetched bits according to its own instruction encoding rules -- this could lead to a potential execution of an unintended instruction or raising an illegal-instruction exception.  

#### Linker scripts:  
A linker script helps determine where sections of the compiled program are placed within the target's memory address space. It can also define symbols corresponding to existing memory locations.  

Upon the build directory populating through ```idf.py set-target esp32c3```, the user will now have a compiler and a linker participating in the development process.  

Why is only the compiler generating valid RISC-V instructions for a ```main.c``` file not sufficient to produce working firmware?  
The linker determines where program sections reside in the memory address space, but it does not directly allocate CPU registers or cache locations:  
```text
Resource                                     Primarily managed by
General-purpose CPU registers                 Compiler
Cache contents                             Cache hardware and system software
Program section addresses                       Linker
Loading and init program sections         Bootloader and startup code
Stack and heap usage at runtime           Runtime env and application
```
What the linker does ...  
Consider another C program:  
```text
int counter = 5;
int result;

const char message[] = "Hello";
void app_main(void) {
        result = counter + 1;
}
```
The different elements in the above code typically belong to different executable sections:  
- .text: executable instructions (app_main())  
- .rodata: read-only data (message[])  
- .data: initialized writable data (counter = 5)  
- .bss: zero-initialized data (result)  

The linker uses its linker scripts to determine appropriate addresses for these sections, respecting the available memory regions and their constraints -- writable variables need to reside in writable memory during execution.  

Many projects usually contain multiple independently compiled C files ...  
Example: a file ```led.c``` might contain a function call that is implemented in a separate file like ```gpio_mmio.c```  
During compilation, the compiler can generate the function call without knowing its final destination address -- the linker subsequently resolves that reference:  
```text
led.c                    gpio_mmio.c
  │                           │
  ▼                           ▼
led.c.obj               gpio_mmio.c.obj
  │                           │
  └───────────┬───────────────┘
              ▼
            Linker
              │
              ▼
       Resolve references
       Assign addresses
       Apply relocations
              │
              ▼
       led_circuit.elf
```
The linker's two main responsilities:  
1) Symbol resolution: connecting references to their definitions.  
2) Section placement and relocation: establishing addresses and adjusting address-dependent references.  
"The linker takes separate pieces of code, matches up all the names so nothing is missing, puts everyhting in its final parking spot, and fills in the exact addresses so the computer knows where to jump."  

#### Linking errors  
Suppose: declare a function in ```gpio_mmio.h```  
You can call the function from ```led.c```, but forget to implement it in ```gpio_mmio.c``` --- this is a linker error  
The distinction is between a function declaration and a function definition.  

Compilation: suppose you have these files:  
```text
gpio_mmio.h
void gpio_set_high(unsigned int pin);  # declaration exists

led.c
#include "gpio_mmio.h"
void led_on(void) {
        gpio_set_high(4); # function call exists
}

gpio_mmio.c
// empty implementation file # function definition missing 
```
When the compiler processes ```led.c```, it sees the function declaration in ```gpio_mmio.h```.  
That declaration provides enough information to determine:  
- The function's name.  
- The number and types of arguments.  
- Its return type.  
- How to generate the function call according to the calling convention.  

The compiler does not need the function's implementation at this stage. It can leave an unresolved external symbol in the object file.  

Linking:  
```text
    led.c.obj                   gpio_mmio.c.obj
needs gpio_set_high           missing definition
                        |
                      Linker
          searches for the referenced symbol
                        |
                   Linker error
         undefined reference to 'gpio_set_high'
```
The linker cannot find a definition for the function, so it cannot resolve the reference.  

Some general rules consist of:  
If the problem is a missing header file, then the problem is detected by the preprocessor.  
If the problem is invalid C syntax, then the problem is detected by the compiler.  
If the problem is an incompatible function argument, then the problem is detected by the compiler.  
If the problem is a declared and called function with no available definition, then the problem is detected by the linker.  
If the problem is an invalid memory access during execution, then the problem is detected by/at runtime/hardware.  

NOTE:   
I have decided to move away from the theory via AI and work hands on with the robot and when questions and issues arise ... I will ask chat.  
My source of theory knowledge will intially come from: "Making Embedded Systems: Design Patterns for Great Software" and "Bare-Metal Embedded C Programming: Develop high-performance embedded systems with C for Arm microcontrollers".

































