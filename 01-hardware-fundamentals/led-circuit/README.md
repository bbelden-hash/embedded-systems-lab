## ESP32 LED Control Through Direct Register Manipulation

#### 1. A simple emit:
The first experiment I have chosen to do feels necessary. Lighting an LED. When I was thinking about where to start with this dive; it had to be this.  

From Ohm's law (V=IR):  
- Supply voltage: 3.3V  
- Color LED forward voltage: ~2.0V  
- Resistor: 330R  

The resistor does not need to absorb the entire 3.3V. The LED uses ~2.0V, leaving the remaining voltage across the resistor.  
```V_R = 3.3 - 2.0 = 1.3V```  
Calculating the current: ```I = 1.3/330```, ```I = 0.00394 A```  
```I ~~ 3.94 mA```  
As 1.3 represents the voltage pushing through the resistor and 330 is the resistance, why does ~3.94 mA represent the current per the LED?  
Connection in series: same current flows through both components because there is only one path for current -- current same through every component.  

GPIO3: default drive strength of ```10 mA```  
Drive strength settings does not require one to use full 10 mA. Don't confuse an absolute maximum rating with a normal operating target. Designing with comfortable margins rather than trying to extract the maximum possible current from GPIO.  
For the first experiment -- ```~4 mA```  

The electrical path will be:  
1) ESP32-C3 GPIO3  
2) 330 resistor  
3) LED anode (p-side)  
4) LED cathode (n-side)  
5) ESP32-C3 GND (0V)  

LED light ...  when the GPIO3 is configured as an output and set HIGH:  
GPIO3 provides ~3.3V  
Current flows through the resistor  
Current passes through the forward-biased LED  
Current returns to GND  
The LED emits light  
When GPIO3 is set LOW, there is ~0V across the complete series circuit, so the LED turns off.  

LED1 electrical schematic (figure 1):  
<img src="images/led1_electrical_schematic.png" alt="LED1" width="500">  

#### Resistor:
A typical four-band 330R resistor with a 5% tolerance has the following color bands:  
Band 1: Orange, 3  
Band 2: Orange, 3  
Band 3: Brown, x 10  
Band 4: Gold, +-5% tolerance  
33 x 10 = 330R  
When measuring the resistance; the selection on the multimeter was the 2k range.  
Always perform resistance measurements on unpowered components and circuits.  

#### Experiment 1 mesurements ~  
Component: R1
Nominal resistance: 330R  
Measured resistance: ~337R  
Percentage deviation: +2.12%  
Measurement instrument: Klein Tools MM325  
Measurement range: 2kR  

#### LED polarity -- orientation  
- Anode (A): longer lead  
- Cathode (K): shorter lead and flat edge of the housing  

An LED is a semiconductor diode that emits light when sufficient forward current flows through it.  

Forward and reverse bias:  
Forward bias: Anode at higher voltage than cathode. With sufficient voltage, the LED conducts.  
Reverse bias: Cathode at higher voltage than anode. Normally, only a tiny leakage current flows.  
When calculating the required resistor, assumed forward voltage of LED had 2.0V.  
Forward voltage is the voltage across the LED when it conducts a particular forward current.  

#### The LED circuit  
Three electrical nodes:
```text
Node        Breadboard connections            Connected components
N1             A30, B30                       GPIO3 to resistor input
N2             B40, D40                    Resistor output to LED anode
N3             A42, D42                       LED cathode to GND
```
1) Place the resistor:  
Insert 330R resistor into -  
First lead: ```B30```  
Second lead: ```B40```  
2) Place the LED:  
Insert the red LED into -  
Anode: ```D40```  
Cathode: ```D42```  
3) Install the jumper wires:  
GPIO3 jumper: ```A30```  
GND jumper: ```A42```  

Because the LED and the resistor share the same internal metal strip in the breadboard (```B40``` and ```D40```) this requires no jumper wire. Sharing the same internal metal strip creates the electrical connection between the resistor and LED.  

##### Verifying continuity within each node  
Klein Tools MM325:  
* Black probe in ```COM```  
* Red probe in ```V(ohms)```  
* Dial set to audible continuity mode.  

The three tests:  
Black probe: A30 jumper, Red probe: Resistor lead at B30 -- N1 to N2  
Black probe: Resistor lead at B40, Red probe: LED anode at D40 -- N2 to N3  
Black probe: LED cathode at D42, Red probe: A42 jumper -- N1 to N3  
After the three tests, switch the multimeter to the 2kR range and measure between N1 and N2.  
This confirms that the resistor has not been accidentally bypassed during assembly.  

Another test is to isolate the LED --  
Insert a spare jumper into A40 (N2)  
Use the existing jumper in A42 (N3)  
Set the multimeter to diode test mode  
Connect the red probe to A40 and the black probe to A42  -- forward bias ~1.7-2.0V  

Final short-circuit check  
Set multimeter to continuity mode.  
Connect the probes to the jumpers at A30 and A42  
Hold them steadily for three seconds, ensuring the exposed metal ends do not touch each other.  
Reverse the probes and repeat.  

#### Separating hardware verification from software verification  
Temporarily powering the LED using the ESP32-C3's 3.3V supply pin instead of GPIO3.  
Why use the 3.3V pin first?  
- If the LED illuminates using the 3.3V supply, know our physical circuit works.  
- If it subsequently fails when connected to GPIO3, we can concentrate on GPIO configuration and firmware.  
```text
ESP32-C3 pin            Breadboard connection
3.3                         A60
G (Ground)                  A61

ESP32-C3 3.3V (A60)
     |
   Jumper
     |
    A30
     |
 B30 ----[330R]---- B40
                     |
                    D40 (Anode)
                     |
                    LED
                     |
                    D42 (Cathode)
                     |
                    A42
                     |
                   Jumper
ESP32-C3 GND (A61)       
```

### Firmware creation for ```led-circuit```  
Objective: control external LED through direct memory-mapped GPIO register manipulation, without using the ESP-IDF GPIO driver.  

NOTE:  
CMakeLists.txt -- defines the project and integrates it with the ESP-IDF build system.  
/<source_dir>/CMakeLists.txt -- tells the build system which source files belong to the application component.  
One operates at the project level, while the other operates at the component level.  

#### Understanding component dependencies  
LED component will rely on the GPIO component to manipulate the hardware.  

main -- application logic  
| (uses)  
led -- device-level operations  
| (PRIV_REQUIRES gpio_mmio)  
gpio_mmio -- hardware-level operations  

Choosing a private dependency because design of ```led.h``` so that users of the LED component do not need access to the GPIO driver's interface.  
For example:  
- ```main.c``` includes ```led.h```  
- ```led.c``` includes ```gpio_mmio.h```  
- ```led.h``` not includes ```gpio_mmio.h```, but ```led.c``` includes ```led.h```  

#### sdkconfig  
```sdkconfig``` contains settings governing the behavior of the ESP-IDF and its various components, including:  
- Target microcontroller.  
- Compiler optimization.  
- FreeRTOS configuration.  
- CPU configuration.  
- Watchdog timers.  
- Logging behavior.  
- Flash memory configuration.  

#### build/  
This directory contains the generated build instructions and will eventually contain our compiled firmware artifacts.  
Unlike the source code, the contents of this directory can be regenerated by the build system.  

#### First firmware compilation:  
execute: ```idf.py build```  
The build involves several distinct stages:  
```text
     C source files (.c)
              │
              ▼
        Preprocessor
              │
              ▼
          Compiler
              │
              ▼
          Assembler
              │
              ▼
     Object files (.obj)
              │
              ▼
     Static libraries (.a)
              │
              ▼
           Linker
              │
              ▼
     Executable file (.elf)
              │
              ▼
      Image conversion
              │
              ▼
      Firmware image (.bin)
```

Expected artifacts:  
led_circuit.elf: linked application executable containing machine code, symbols, and potentially debugging information.  
led_circuit.bin: Application image suitable for writing to flash memory.  
led_circuit.map: Detailed information about symbol addresses and memory allocation.  
bootloader.bin: second-stage bootloader image.  
partition-table.bin: Binary description of the flash partition layout.  

```idf.py set-target esp32c3``` configures the project to target the ESP32-C3 architecture and hardware  
```idf.py build``` builds the firmware ... the compiler itself executes on the Dell x86-64 processor, but the machine instructions it generates are intended for the ESP32-C3's RISC-V processor.  

If one were to make an analogy in relationship to cooking: configuring is checking your pantry for ingredients and writing out the tailored recipe, while building is actually turning on the stove and making the meal.  

Suppose the user disconnected the ESP32-C3 from the host computer entirely and then executed: ```idf.py build``` ...  
Would our firmware still compile and link successfully?  
Downloading the ESP-IDF repository provided the framework, libraries, hardware definitions and build infrastructure -- what was also installed was the RISC-V cross-compilation toolchain.  
These provide everything the host system needs to build the firmware:  
```text
                       Dell XPS 13
    src code | ESP-IDF | Cross-compiler | Linker scripts
                            |
                            |
                      led_circuit.bin
------------------------------------------------------------------
Flashing and execution -- hardware required
        Dell --USB--> ESP32-C3
```
1) Before linking:  
When the compiler and assembler produce relocatable object files (```.o```), those files contain things such as:  
Machine instructions  
Global variables  
Symbol tables  
Sections  
Relocation entries  
At this point, the final runtime memory addresses generally have not been determined.  
2) During linking:  
The linker receives a linker script, which describes the available memory regions and provides rules for placing sections within those regions.  
The linker will now know:  
Which memory regions exist.  
Where each region begins.  
How much memory each region contains.  
Which sections belong in each region.  
```text
Object files                    | Linker script
.text: instructions             | Memory regions
.rodata: constants              | ORIGIN
.data: initialized globals      | LENGTH
.bss: zero-initialized globals  |-------------------------
                                | Section placement rules
                                | SECTIONS
----------------------------------------------------------
|                            |                           |
                          Linker
      Symbol resolution, section placement and relocation
                             |
Linked ELF -- runtime memory layout
0x10000000 .text
0x10001000 .rodata
0x20000000 .data
0x20000100 .bss
```
When the flash enacts for the ESP32-C3, the ESP-compatible application image contains segment information that the bootloader uses to load or map firmware into the appropriate memory regions.  

#### The ELF format:  0x7F 0x45 0x4C 0x46
Conceptual representation:  
```text
led_circuit.elf
│
├── ELF header
│   ├── Target architecture
│   ├── Endianness
│   └── Entry point address
│
├── Program headers
│   └── Segment loading information
│
├── Sections
│   ├── Machine instructions
│   ├── Initialized data
│   ├── Read-only data
│   ├── Symbol tables
│   ├── String tables
│   └── Debugging information
│
└── Section header table
    └── Section descriptions
```
Examing the internal structure and metadata of ELF files without executing them: ```readelf```  
```riscv32-esp-elf-readelf -h build/led_circuit.elf```  
Conceptual Locations Example:  
```text
Location          Address or offset       Relative to               
Flash storage        0x00010000          Begininng of flash memory
Runtime memory       0x403802EC          CPU address space
ELF file             52 (0x34)           Beginning of the ELF file
```
Section view: primarily concerned with linking, organization and debugging  
Segment view: primarily concerned with loading and execution.  

Reading the ELF section header table:  
```riscv32-esp-elf-readelf -SW build/led_circuit.elf```  
The actual addresses assigned by the linker to our firmware  
The output from the above terminal command will contain the following fields:  
* ```Nr```: Section index  
* ```Name```: Section name  
* ```Type```: Type of section contents  
* ```Addr```: Assigned runtime address, if applicable  
* ```Off```: Byte offset within the ELF file  
* ```Size```: Section size in bytes, expressed in hexadecimal  
* ```ES```: Entry size for sections containing fixed-size entries  
* ```Flg```: Section attribute flags  
* ```Lk```: Associated section index  
* ```Inf```: Additional section-specific information  
* ```Al```: Alignment requirement in bytes  

NOTE:  
```PROGBITS```: contains actual bytes within the ELF file.  
```NOBITS```: describes memory space without storing corresponding payload bytes in the file.  

Inspecting ELF program headers:  
```riscv32-esp-elf-readelf -lW build/led_circuit.elf```  
The columns in correspondence to the program header output:  
* ```Type```: Purpose of the program header  
* ```Offset```: Starting byte offset within the ELF file  
* ```VirtAddr```: Starting virtual or runtime address  
* ```PhysAddr```: Physical address field  
* ```FileSiz```: Size of the segment's file image  
* ```MemSiz```: Size of the segment's memory image  
* ```Flg```: Read, write and execute attributes  
* ```Align```: Segment alignment requirement  

Segment types:  
```RISCV_ATTRIBUT``` (1): RISC-V architectural metadata  
```LOAD``` (6): Describes loadable memory regions  
```GNU_STACK``` (1): Describes intended stack permissions  

#### Examining the linker map  
Helps one understand why the linker produced a particular memory layout.  
```readelf``` examines the finished executable, the linker map provides details about the linking process itself.  
* Which input object files contributed to output sections.  
* Where individual functions and variables were placed.  
* Which linker-defined symbols were created.  
* Where alignment and padding were introduced.  

#### To correct the flash configuration:  
```idf.py menuconfig```: provides an interactive terminal interface for configuring ESP-IDF. It manages the configuration values and their dependencies in ```sdkconfig```.  

#### Flash and monitor  
```idf.py -p /dev/ttyACM0 flash monitor```  -- compiled RISC-V application finally executes on the microcontroller  

## Experiments  

#### Experiment 1  
Blink a led while keeping the processor occupied using software delays. Software delay function can be found: ```led-circuit/components/delays/delays.c```  
The delay is implemented by using a simple 'for' loop and in-between each delay GPIO4 is set HIGH then cleared LOW ...  
An analysis of the delay RISC assembly can be found: ```led-circuit/analysis/experiment_1_disassembly.txt```  
The circuit used to control the LED is the simple LED1 circuit -- the image can be found above (figure 1)  

#### Experiment 2  
Wiring multiple LEDs using different GPIO pins as sources and the same 'G' pin as ground.  
The electrical schematic, LED4 (figure 2):  

<img src="images/LED4.png" alt="LED4" width="500">  












