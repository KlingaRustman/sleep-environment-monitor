# Hardware Documentation

## 1. Components used
For my Sleep Environment Monitor, I used components from the ELEGOO UNO R3 Super Starter Kit. I selected these components because I wanted to measure three environmental factors that can influence sleep quality and provide immediate visual feedback.

- Arduino UNO R3, which collects sensor measurements, processes the data and controls the RGB LED.
- Breadboard, allows me to connect the components without soldering.
- DHT11 sensor, measures the temperature in degrees Celsius and relative humidity as a percentage.
- Photoresistor, detects changes in the surrounding light level.
- RGB LED, provides visual feedback about the environmental conditions using different colours.
- Three 220 Ω resistors, protect the RGB LED by limiting the electrical current flowing through each colour.
- One 10 kΩ resistor, works together with the photoresistor to create a voltage divider. This converts changes in light into changes in voltage that the Arduino can measure.
- Jumper wires, connect the components to the breadboard and Arduino.
- USB cable, supplies power to the Arduino and transfers sensor data to my computer.

## 2. How my components are connected
I connected all the components using a breadboard and jumper wires. The Arduino receives power through the USB cable connected to my computer.

- Light sensor --> I placed the photoresistor in positions A5 and A7 on the breadboard. I connected a jumper wire from B5 to the Arduino's 5V pin and another from C7 to analogue pin A0. I placed a 10 kΩ resistor between B7 and the negative power rail at position -7. I then connected the negative power rail at position -6 to GND on the Arduino. Together, the photoresistor and the 10 kΩ resistor create a voltage divider that allows the Arduino to measure changes in light intensity. The Arduino returns a raw value between 0 and 1023. Lower values represent darker conditions, while higher values represent brighter conditions.
- Temperature and humidity sensor --> I placed the DHT11 sensor module in positions A15,
A16 and A17 on the breadboard. I connected three jumper wires. E15 to digital pin 2 on the Arduino to transfer data. E16 to E5 to share the 5V power supply with the photoresistor. E17 to GND on the digital side of the Arduino. The DHT11 measures temperature in degrees Celsius
and relative humidity as a percentage. The Arduino reads these measurements every two seconds. 
- RGB LED --> I placed the four legs of the RGB LED in positions A25, A26, A27 and A28 on the breadboard. I connected three 220 Ω resistors to protect the LED. E25 to H25. E27 to H27. E28 to H28. I then connected four jumper wires. E26 to GND on the power side of the Arduino. J25 to digital pin 9. J27 to digital pin 10. J28 to digital pin 11. The RGB LED provides visual feedback based on the sensor measurements. It changes colour automatically depending on the environmental conditions. Green – Optimal conditions. Yellow – Moderate warning. Red – Poor conditions. Blue – Temperature or humidity sensor error.
I connected the Arduino to my computer using a USB cable. Every two seconds, the Arduino sends the temperature, humidity and light measurements to Node-RED in JSON format using serial communication at 9600 baud. Node-RED processes the measurements and displays them on my dashboard.

## 3. Wiring diagram

The wiring diagram shows how I connected the sensors, resistors and RGB LED to the Arduino.

![Wiring diagram](images/wiring.png)

## 4. Photographs of my setup

### Complete setup

This photograph shows my complete Sleep Environment Monitor connected to the Arduino.

![Complete setup](images/overview.jpeg)

### Close-up of the connections

This photograph shows how I connected the sensors, resistors and RGB LED using the breadboard.

![Detailed connections](images/detail.jpeg)








