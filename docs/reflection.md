# Personal Reflection

## 1. My original plan

My original idea was to create a Sleep Environment Monitor that could help people understand whether their bedroom environment was suitable for sleeping. I wanted to create something practical that I could also use in my own room. My plan was to measure temperature, humidity and light intensity using an Arduino and display the measurements on a Node-RED dashboard.

## 2. What I actually developed

The final result includes the three measurements I originally planned, but I also developed additional features throughout the project. I added historical charts, rolling averages, colour-coded indicators and automatic recommendations. I also connected an RGB LED that provides immediate feedback about the environmental conditions.

One thing I particularly like about my project is that it helps users understand what the measurements mean and suggests how they could improve their sleeping environment.

## 3. Challenges and solutions

One of the biggest challenges was understanding how the hardware and software communicate with each other. I worked through this by testing individual components before combining them into one system.

I also experienced problems with the serial connection between the Arduino and Node-RED. After reconnecting my Arduino, my computer assigned it a different serial port. I solved this by checking the available ports in Terminal and updating the configuration in Node-RED.

Another interesting challenge was testing the light sensor. Initially, I expected complete darkness when covering the sensor with my finger. However, the sensor returned a value
of 132. When I tested it in a completely dark room, the value dropped to between 1 and 2. This taught me the importance of testing my assumptions in different conditions.

## 4. What I learned

Throughout this project, I developed my understanding of electronic components, Arduino programming, JavaScript, JSON and Node-RED.

I learned how to collect sensor measurements, process data and present information in a way that is understandable for the user. This was also my first time using Git and Terminal this extensively. I became more comfortable using commands and understood the importance of tracking changes throughout a project.

I used ChatGPT to support my learning and development. However, I made sure that I understood the purpose of the code and why it was structured the way it was.

## 5. What I would improve in the future

If I had more time, I would allow users to customise their preferred temperature, humidity and light thresholds directly through the dashboard. I would also like to store measurements in a database to compare environmental conditions across several nights. If I were to start this project again, I would spend more time learning how to write each function independently before integrating it into the complete system.

Finally, I would create a physical enclosure for the components to make the monitor more practical and visually appealing for everyday use.