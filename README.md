# Sleep Environment Monitor

## 1. Project concept

The idea behind my project was to create a system that helps people understand whether their bedroom environment is suitable for sleeping. My Sleep Environment Monitor measures three environmental factors: temperature, humidity and light intensity.

The measurements are collected using an Arduino UNO R3 and displayed on a live Node-RED dashboard. The dashboard allows users to follow changes over time and receive automatic recommendations on how to improve their sleeping environment.

I also included an RGB LED that changes colour depending on the environmental conditions. This allows users to quickly understand whether their environment needs improvement without having to check their computer.

## 2. Target audience

My target audience is people who want to improve their sleeping environment.

## 3. Tier 1 requirements

I developed my Sleep Environment Monitor according to the tier 1 requirements.

- [x] Two physical sensors – A photoresistor and a DHT11 temperature and humidity sensor.

- [x] One physical output – An RGB LED that automatically changes colour depending on the sensor measurements.

- [x] Serial communication – The Arduino sends sensor measurements to Node-RED in JSON format every two seconds.

- [x] Data validation – Node-RED checks incoming data and ignores invalid measurements.

- [x] Real-time dashboard – Three gauges display the current temperature, humidity and light level.

- [x] Historical charts – Three line charts display how the measurements change over time.

- [x] Two calculated statistics – Node-RED calculates the rolling average temperature and humidity using the latest 30 valid measurements.

- [x] Automatic alerts – Colour-coded indicators warn the user when environmental conditions are outside the defined thresholds.

- [x] Data conversion – The dashboard displays both the raw light measurement and its converted percentage.

- [x] Structured Arduino code – The code is divided into separate functions with comments explaining their purpose.

## 4. Hardware and software

### Hardware

I used the following components from the ELEGOO UNO R3 Super Starter Kit.

- Arduino UNO R3
- Breadboard
- DHT11 temperature and humidity sensor
- Photoresistor (LDR)
- RGB LED
- Three 220 Ω resistors
- One 10 kΩ resistor
- Jumper wires
- USB cable

A detailed explanation of the connections, wiring diagram and photographs can be found in my
[Hardware Documentation](docs/hardware.md).

### Software

- Arduino IDE – Used to write and upload my Arduino code.
- Node.js – Required to run Node-RED.
- Node-RED – Used to receive, process and analyse sensor data.
- Node-RED Dashboard 2.0 – Used to create the interactive dashboard.
- Git – Used to track changes throughout the project.

### Arduino libraries

- DHT sensor library by Adafruit
- Adafruit Unified Sensor

### Additional Node-RED packages

- node-red-node-serialport
- @flowfuse/node-red-dashboard

## 5. How the system works

### Step 1 – Collecting measurements

The Arduino collects measurements from the photoresistor and the DHT11 sensor every two seconds. I used the millis() function to control the measurement interval without pausing the entire program.

### Step 2 – Processing the measurements

The Arduino converts the raw light measurement into a percentage and compares the sensor measurements with predefined thresholds.

Depending on the results, the RGB LED changes colour.

- Green – Optimal conditions.
- Yellow – Moderate warning.
- Red – Poor conditions.
- Blue – Temperature or humidity sensor error.

### Step 3 – Sending data to Node-RED

The Arduino sends the measurements through the USB cable using serial communication at 9600 baud.

The measurements are sent in JSON format, which allows Node-RED to identify each measurement by its name.

Example of data sent by my Arduino:

    {"light":586,"lightPercent":57.3,"temperature":28.2,"humidity":30.0}

### Step 4 – Processing data in Node-RED

Node-RED receives the JSON data and checks whether the measurements are valid. The data is then separated into light, temperature and humidity measurements. Node-RED also calculates rolling averages and evaluates the environmental conditions using predefined thresholds.

### Step 5 – Displaying results and recommendations

The dashboard displays live measurements using gauges, historical charts and colour-coded status indicators. It also provides automatic recommendations based on the current measurements.

For example, if the room is too bright, the dashboard recommends closing the curtains or dimming the lights. When the room becomes dark enough, this recommendation
automatically disappears.

### Selection of thresholds

For temperature, I selected a range of 17°C to below 21°C. According to Cleveland Clinic, a bedroom temperature of 15–19°C is recommended for sleeping. My selected range allows for slightly warmer conditions since I do not like being cold.

For humidity, I selected a range of 40% to below 60%. The Sleep Foundation recommends keeping indoor humidity below 60%.

For light, I selected the following thresholds.

- 0–99 – Dark.
- 100–499 – Some light.
- 500–1023 – Too bright.

The National Institutes of Health recommends sleeping in a dark environment. I tested my light thresholds under different lighting conditions to evaluate whether they worked in practice.

The thresholds are practical guidelines for my project.

## 6. Calculated statistics

I implemented two calculated statistics in Node-RED using a JavaScript function called Calculate statistics.

### Average temperature

Node-RED stores the latest 30 valid temperature measurements and calculates their average by adding them together and dividing the total by the number of stored measurements.

### Average humidity

The same calculation is performed using the latest 30 valid humidity measurements.

### Why I chose rolling averages

Since the Arduino sends measurements every two seconds, 30 measurements represent approximately one minute of data.

When a new measurement arrives, the oldest measurement is removed once the limit of 30 is reached. The average is then recalculated automatically.

I chose rolling averages because individual measurements can change temporarily. The averages provide a more stable overview of the environmental conditions and make it easier to understand whether the room is consistently too warm, too cold, too dry or too humid.


## 7. Light conversion

The Arduino reads the light sensor through analogue pin A0 and returns a raw value between 0 and 1023. I converted this raw value into a percentage to make the measurement easier for the user to understand.

### Formula

Light percentage = (Raw light value / 1023) × 100

### Example

During my testing, I received a raw light value of 463 in normal daylight.

(463 / 1023) × 100 = 45.3%

The dashboard displays both the original raw value and the converted percentage.

### Test results

I tested the light sensor under four different lighting conditions and received the following results.

- Dark room – 1–2 (0.1–0.2%)
- Covered with my finger – 132 (12.9%)
- Normal daylight – 463 (45.3%)
- Flashlight – 958 (93.6%)

These results show that the measured value increases when the sensor receives more light.

The percentage makes the raw measurements easier to understand. However, 100% only means that the sensor has reached the maximum value the Arduino can read. It does not mean that the environment has reached the maximum possible brightness.

## 8. Installation and running instructions

### Step 1 – Connect the hardware

Connect the components according to the wiring diagram in my [Hardware Documentation](docs/hardware.md).

Connect the Arduino UNO R3 to the computer using a USB cable.

### Step 2 – Install the Arduino software

1. Download and install Arduino IDE.
2. Open the Library Manager.
3. Install the DHT sensor library by Adafruit.
4. Install Adafruit Unified Sensor.
5. Open arduino/LightSensor/LightSensor.ino.
6. Select Arduino UNO and the correct serial port.
7. Upload the code to the Arduino.
8. Close the Serial Monitor.

### Step 3 – Install Node-RED

Install Node.js and npm on the computer.

Open Terminal and install Node-RED using the command:

    npm install -g node-red

Start Node-RED using the command:

    node-red

Open the following address in a web browser:

http://localhost:1880

### Step 4 – Install the required Node-RED packages

Open the Node-RED menu and select Manage palette.
Under Install, search for and install both packages.

- node-red-node-serialport
- @flowfuse/node-red-dashboard

### Step 5 – Import the Node-RED flow

1. Open the Node-RED menu.
2. Select Import.
3. Select the node-red/flows.json file from this repository.
4. Click Import.
5. Double-click the Arduino UNO USB node.
6. Select the correct serial port for the Arduino.
7. Set the baud rate to 9600.
8. Click Done and Deploy.

### Step 6 – Open the dashboard

Open the following address in a web browser:

http://localhost:1880/dashboard/page1

The dashboard should now display live measurements, historical charts, calculated averages, environmental assessments and recommendations.

### Troubleshooting

During development, I experienced a connection problem because my Arduino was assigned a different serial port after reconnecting it.

I solved this by checking the available serial ports on my Mac using the following Terminal command:

    ls /dev/cu.*

I then updated the serial port in Node-RED and deployed the flow again.

The Arduino Serial Monitor should remain closed while Node-RED is using the serial connection.

## 9. Testing and documentation

Throughout the project, I performed several tests to check whether the hardware and software worked together as expected.

I tested the light sensor under different lighting conditions, simulated four environmental scenarios to test the RGB LED and checked whether the dashboard automatically updated its recommendations when the environment changed.

All four simulated RGB LED tests were successful. The dashboard also responded correctly when I changed the lighting conditions.

More detailed information about my testing, results and hardware connections can be found below.

- [Testing documentation](docs/testing.md)
- [Hardware documentation](docs/hardware.md)
- [Wiring diagram](docs/images/wiring.png)
- [Complete setup](docs/images/overview.jpeg)
- [Close-up of the connections](docs/images/detail.jpeg)
- [Personal reflection](docs/reflection.md)

## 10. Sources and use of AI

### Tools and resources

- ELEGOO UNO R3 Super Starter Kit
- Arduino IDE
- Node-RED and Node-RED Dashboard 2.0
- Adafruit DHT sensor library
- Adafruit Unified Sensor library
- Git
- ChatGPT by OpenAI

### External sources

- Cleveland Clinic – The Best Temperature for Sleep
  https://health.clevelandclinic.org/what-is-the-ideal-sleeping-temperature-for-my-bedroom

- Sleep foundation – Bedroom Humidity
  https://www.sleepfoundation.org/bedroom-environment/humidity-and-sleep

- National Institutes of Health – Healthy Sleep Habits
  https://www.nhlbi.nih.gov/health/insomnia/treatment

Accessed 13 December 2026.

### Use of artificial intelligence

During this project, I used ChatGPT as a learning and development tool. It helped answering question on components and functions on the breadboard. It helped me understand how to develop Arduino code and create JavaScript functions in Node-RED. I was really eager to understand the code throughout the project and why it was structured the way it was. 

I also used ChatGPT to troubleshoot technical problems, understand Git commands (since its my first time using git and the terminal this much for a project). It also gave me tips how I should structure this text with the hashtags. 

I physically assembled the circuit, configured the dashboard and tested the system under different environmental conditions. I used the results from my own experiments to evaluate how the system worked.

ChatGPT also assisted me in creating the wiring diagram based on the physical connections I provided.
