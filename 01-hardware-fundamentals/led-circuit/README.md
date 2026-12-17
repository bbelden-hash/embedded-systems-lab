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

LED1 electrical schematic:  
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






