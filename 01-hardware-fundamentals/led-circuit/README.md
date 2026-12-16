## ESP32 LED Control Through Direct Register Manipulation

#### 1. A simple emit:
The first experiment I have chosen to do feels necessary. Lighting an LED. When I was thinking about where to start with this dive; it had to be this.  

From Ohm's law (V=IR):  
- Supply voltage: 3.3V  
- Color LED forward voltage: ~2.0V  
- Resistor: 330  

The resistor does not need to absorb the entire 3.3V. The LED uses ~2.0V, leaving the remaining voltage across the resistor.  
```V_R = 3.3 - 2.0 = 1.3V```  
Calculating the current: ```I = 1.3/330```, ```I = 0.00394 A```  
```I ~~ 3.94 mA```  
As 1.3 represents the voltage pushing through the resistor and 330 is the resistance, why does ~3.94 mA represent the current per the LED?  
Connection in series: same current flows through both components because there is only one path for current -- current same through every component.  



