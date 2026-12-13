Testing throughout the project

1. Light Sensor testing
I did a light sensor test to see that my measurements were correct and that the dashboard removed recommendations regarding the light when I covered the arduino. Initially, I expected the sensor to detect complete darkness when I covered it with my finger. However, the sensor still returned a value of 132. I then tested it in a completely dark room and received
values between 1 and 2. This helped me understand that covering the sensor with a finger was not a reliable way to simulate complete darkness.I tried dark room, normal lightning and flashlight. I received the results in raw value, 1-2 for dark room, 132 when I covered with my finger, normal daylight was 463 and flashlight 958. I kept my original thesholds on 0-99 dark, 100-499 some light, 500-1023 too bright. 

2. RGB LED testing
I temporarily replaced the real sensor measurements with simulated values in the Arduino code. This allowed me to test different environmental conditions without physically changing the temperature, humidity or lighting in my room. I tested four different scenarios. Green indicated optimal conditions, yellow indicated a moderate warning, and red indicated poor conditions. I also tested how the system would respond to a sensor reading failure, which was indicated by a blue light. The LED changed colour approximately every five seconds, allowing me to visually confirm that each scenario worked as expected. All four tests were successful. After completing the tests, I removed the temporary testing code and restored the original code so that the RGB LED would react to real-time sensor measurements again.

3. Dashboard testing
I tested whether the Node-RED dashboard responded to changes in the physical environment. When I switched off the lights, the dashboard changed the light status to Dark and automatically removed the recommendation to reduce the lighting.

4. Testing conclusion
The tests showed that the sensors, Arduino, RGB LED and Node-RED dashboard work together. The system can collect environmental measurements, process data and provide automatic feedback.
