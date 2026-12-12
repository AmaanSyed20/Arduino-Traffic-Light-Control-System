# Arduino Traffic Light Control System

An ongoing Embedded Systems lab project at Hochschule Hamm-Lippstadt. The project explores how Arduino microcontrollers can control vehicle and pedestrian traffic signals using timed sequences, finite state machines, UART communication, sensor-based detection and ultrasonic speed measurement.

## Project tasks

| Task | Focus | Files |
|---|---|---|
| [Task 1](./Task%201/) | Program a four-state vehicle signal | Arduino sketch, state diagram and Tinkercad simulation |
| [Task 2](./Task%202/) | Design a push-button pedestrian crossing | State diagram, circuit image and Tinkercad simulation |
| [Task 3](./Task%203/) | Build the Task 1 vehicle signal on a breadboard | Hardware demonstration video |
| [Task 4](./Task%204/) | Build the Task 2 pedestrian crossing on a breadboard | Hardware demonstration video |
| [Task 5](./Task%205/) | Coordinate two Arduino controllers using UART | Hardware demonstration video |
| [Task 6](./Task%206/) | Implement a smart traffic light system using IR and ultrasonic sensors | Arduino sketches, wiring diagram, state machine, class diagram, sequence diagram and hardware demonstration videos |
| [Task 7](./Task%207/) | Implement ultrasonic speed measurement and speed-dependent pedestrian crossing restrictions | Arduino sketches, wiring diagram, state machine, class diagram, sequence diagram and hardware demonstration videos |

## How the controller develops

The first controller repeats a 13-second sequence using three LEDs. The second design introduces a push-button input and a separate pedestrian signal. An all-red interval separates the end of vehicle movement from the start of the crossing phase. A second all-red interval precedes the return to vehicle green.

Tasks 3 and 4 transfer these designs from simulation to physical breadboard prototypes.

Task 5 introduces a distributed control architecture using two Arduino Uno microcontrollers communicating through UART. Vehicle and pedestrian traffic control responsibilities are divided between the two controllers.

Task 6 replaces the conventional pedestrian push button with an infrared sensor and introduces an HC-SR04 ultrasonic sensor. Pedestrian crossing permission depends on whether the measured distance exceeds 50 cm. Invalid ultrasonic measurements prevent crossing permission.

Task 7 extends the system by calculating approaching speed from consecutive ultrasonic distance measurements. A moving average filter reduces measurement fluctuations, while three additional LEDs indicate different speed categories. Pedestrian crossing permission now depends on both distance and approaching speed.

During Task 7 hardware testing, the speed thresholds and averaging window were adjusted to make the intermediate speed category easier to demonstrate. The original laboratory requirements and modified demonstration configuration are documented separately in the Task 7 folder.

## Hardware and technologies

| Category | Components and technologies |
|---|---|
| Microcontrollers | Arduino Uno |
| Programming language | C++ |
| Development environment | Arduino IDE |
| Simulation | Tinkercad |
| Communication | UART, SoftwareSerial |
| Sensors | HC-SR04 ultrasonic sensor, IR obstacle detection sensor |
| Hardware | LEDs, resistors, breadboards and jumper wires |
| Control architecture | Finite state machines, distributed microcontroller control |
| Signal processing | Distance measurement, numerical speed estimation and moving average filtering |
| Documentation | Wiring diagrams, state machine diagrams, sequence diagrams and module diagrams |
| Version control | GitHub |

## Engineering concepts

The project covers the following embedded systems concepts:

- Digital input and output configuration
- LED control and current-limiting resistors
- Timer-based traffic signal sequencing
- Finite state machine implementation
- Inter-microcontroller UART communication
- Infrared pedestrian detection
- Ultrasonic distance measurement
- Numerical speed estimation
- Moving average filtering
- Sensor-dependent control decisions
- Communication timeout handling
- Hardware integration and functional testing
- Technical documentation and version control

## Project status

| Task | Status |
|---|---|
| Task 1 – Vehicle traffic light | Completed |
| Task 2 – Pedestrian crossing design | Completed |
| Task 3 – Vehicle traffic light hardware | Completed |
| Task 4 – Pedestrian crossing hardware | Completed |
| Task 5 – UART communication | Completed |
| Task 6 – Smart traffic light system | Completed |
| Task 7 – Ultrasonic speedometer | Completed |
| Task 8 – T-intersection | Planned |

## Hardware validation

The project combines simulation, physical hardware implementation and functional testing.

Hardware demonstration videos are available in the corresponding task folders. Tasks 6 and 7 include additional technical documentation covering hardware connections, software architecture, communication protocols, control logic and design limitations.

The documented calculations explain the implemented algorithms. Theoretical examples are distinguished from recorded hardware measurements.

The system is an educational laboratory prototype and is not intended for deployment in real traffic infrastructure.

## Future development

The next stage of the project is Task 8, which will extend the existing system to a T-intersection with coordinated main-road and side-road traffic signals while retaining sensor-based pedestrian crossing control.

---

**University:** Hochschule Hamm-Lippstadt  
**Degree Programme:** Electronics Engineering (B.Eng.)  
**Module:** Embedded Systems  
**Project:** Arduino Traffic Light Control System  
**Programming Language:** C++  
**Project Status:** Ongoing – 7 of 8 tasks completed
