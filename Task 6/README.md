# Task 6 – Smart Traffic Light System

**Embedded Systems Laboratory | Hochschule Hamm-Lippstadt**

## 1. Objective

The objective of Task 6 is to extend the existing two-microcontroller traffic light system by replacing the pedestrian push button with an infrared sensor and integrating an ultrasonic sensor to determine whether the pedestrian crossing is clear.

The pedestrian traffic light must remain red whenever a vehicle is detected within 50 cm of the ultrasonic sensor.

## 2. Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Uno | 2 |
| HC-SR04 ultrasonic sensor | 1 |
| IR obstacle detection sensor | 1 |
| Red LED | 2 |
| Yellow LED | 1 |
| Green LED | 2 |
| 220–330 Ω resistor | 5 |
| Breadboards | 2 |
| Jumper wires | As required |
| USB cables | 2 |

## 3. System Architecture

The system consists of two Arduino Uno microcontrollers communicating through UART.

### Arduino 1 – Car Controller

- Controls the vehicle traffic lights.
- Measures distance using the ultrasonic sensor.
- Executes the traffic light state machine.
- Determines whether pedestrian crossing is permitted.
- Transmits crossing permission to Arduino 2.

### Arduino 2 – Pedestrian Controller

- Detects pedestrians using the IR sensor.
- Transmits pedestrian crossing requests.
- Receives crossing permission from Arduino 1.
- Controls the pedestrian traffic lights.

## 4. Pin Assignments

| Component | Arduino 1 | Arduino 2 |
|---|---|---|
| Car red LED | D9 | — |
| Car yellow LED | D7 | — |
| Car green LED | D5 | — |
| Pedestrian red LED | — | D10 |
| Pedestrian green LED | — | D5 |
| Ultrasonic TRIG | D11 | — |
| Ultrasonic ECHO | D12 | — |
| IR sensor signal | — | D8 |
| UART RX | D2 | D2 |
| UART TX | D3 | D3 |

### UART Connections

| Arduino 1 | Arduino 2 |
|---|---|
| D2 (RX) | D3 (TX) |
| D3 (TX) | D2 (RX) |
| GND | GND |

Both sensors receive 5 V and GND from their respective Arduino boards. Each LED is connected through an individual current-limiting resistor.

Both Arduino boards are powered separately through USB and share a common ground.

## 5. Wiring Diagram

![Wiring Diagram](./Wiring_Diagram%281%29.svg)

## 6. Ultrasonic Distance Measurement

The HC-SR04 ultrasonic sensor measures the distance between the sensor and a reflecting object.

A trigger pulse of 10 microseconds initiates the measurement. The duration of the returning echo pulse is used to calculate the distance.

$$
d = \frac{t \cdot c}{2}
$$

Where:

- $d$ = measured distance
- $t$ = echo pulse duration
- $c$ = speed of sound

Using centimetres and microseconds:

$$
d = \frac{t \cdot 0.0343}{2}
$$

The division by two accounts for the outgoing and returning ultrasonic pulse.

Distance measurements are performed every 100 ms.

| Measured Distance | Crossing Condition |
|---|---|
| Greater than 50 cm | Crossing may be permitted |
| 50 cm or less | Crossing blocked |
| No valid echo | Crossing blocked |

## 7. IR Sensor Operation

The IR sensor replaces the conventional pedestrian push button.

When a pedestrian is detected, Arduino 2 sends a crossing request to Arduino 1.

The implementation uses an active-LOW sensor configuration:

| Sensor Output | Meaning |
|---|---|
| LOW (0) | Pedestrian detected |
| HIGH (1) | No pedestrian detected |

A crossing request is generated when the detection state changes from inactive to active. This prevents continuous transmission of crossing requests while the pedestrian remains in front of the sensor.

## 8. State Machine

The vehicle controller uses a finite state machine to coordinate vehicle and pedestrian traffic.

| State | Description | Transition |
|---|---|---|
| CAR_GREEN | Vehicle green, pedestrian red | Pedestrian request received |
| CAR_YELLOW | Vehicle yellow, pedestrian red | After 2 seconds |
| WAIT_CLEAR | Both traffic lights red | Distance > 50 cm and minimum 1 second elapsed |
| PED_GREEN | Vehicle red, pedestrian green | After 5 seconds or unsafe distance |
| ALL_RED | Both traffic lights red | After 1.5 seconds |

After the ALL_RED state, the system returns to CAR_GREEN.

The additional all-red interval provides a separation between pedestrian crossing and the resumption of vehicle traffic.

### State Machine Diagram

![State Machine Diagram](./State_Machine%281%29.svg)

## 9. UART Communication

Communication between the two Arduino boards is implemented using the SoftwareSerial library at a baud rate of 9600.

| Character | Sender | Receiver | Function |
|---|---|---|---|
| R | Arduino 2 | Arduino 1 | Pedestrian crossing request |
| G | Arduino 1 | Arduino 2 | Crossing permitted |
| S | Arduino 1 | Arduino 2 | Crossing prohibited |

Arduino 1 transmits crossing permission every 100 ms.

If Arduino 2 does not receive a valid permission message for more than 500 ms, the pedestrian traffic light returns to red.

This timeout mechanism prevents the pedestrian controller from indefinitely retaining crossing permission following a communication interruption.

### Sequence Diagram

![Sequence Diagram](./Sequence_Diagram%281%29.svg)

## 10. Software Structure

The software is implemented in C++ using the Arduino framework.

The implementation separates sensor measurements, traffic light control, state transitions and UART communication into logical functions.

Timing is implemented using the millis() function, allowing the controllers to perform sensor measurements and communication without long blocking delays during traffic light transitions.

The following module diagram represents the software architecture and the responsibilities of both controllers. The implementation uses procedural C++ rather than custom C++ classes.

### Class / Module Diagram

![Class Diagram](./Class_Diagram%281%29.svg)

## 11. Hardware Testing

The system was developed and tested in multiple stages:

1. Individual testing of the vehicle traffic LEDs.
2. Individual testing of the pedestrian traffic LEDs.
3. Testing of the IR sensor using the Serial Monitor.
4. Testing of ultrasonic distance measurements.
5. Integration of both Arduino controllers through UART.
6. Integration of the sensor-based pedestrian crossing logic.
7. Testing of the complete hardware system.

The individual LED and sensor tests were completed successfully, followed by successful operation of the integrated Task 6 prototype.

### Functional Test Conditions

| Test Condition | Expected Behaviour |
|---|---|
| No pedestrian detected | Vehicle green, pedestrian red |
| Pedestrian detected | Vehicle stopping sequence begins |
| Object within 50 cm | Pedestrian crossing blocked |
| Object beyond 50 cm | Crossing permitted after vehicle traffic stops |
| Invalid ultrasonic measurement | Pedestrian crossing blocked |
| Crossing duration completed | Return to normal traffic operation |
| UART communication interrupted | Pedestrian light returns to red |

Quantitative measurement accuracy and individual transition timings were not recorded separately.

## 12. Hardware Demonstration Videos

The following videos document the physical implementation of Task 6.

### Demonstration 01

[Watch Hardware Demonstration 01](./Task_6_Demo_01.mp4)

### Demonstration 02

[Watch Hardware Demonstration 02](./Task_6_Demo_02.mp4)

## 13. Source Code

The complete Arduino programs are available below:

| File | Description |
|---|---|
| [Arduino 1 – Car Controller](./Arduino_1_Car_Controller.ino) | Vehicle traffic control, ultrasonic distance measurement, state machine and UART communication |
| [Arduino 2 – Pedestrian Controller](./Arduino_2_Pedestrian_Controller.ino) | IR sensor detection, pedestrian traffic control and UART communication |

## 14. Design Decisions

### Sensor-Based Pedestrian Detection

The conventional push button was replaced with an IR sensor to enable contactless pedestrian detection.

### Distance-Based Crossing Permission

A distance threshold of 50 cm was implemented to prevent pedestrian crossing when a vehicle is detected within the crossing area.

### Distributed Control Architecture

Two separate microcontrollers were retained to divide vehicle and pedestrian control responsibilities and demonstrate inter-microcontroller communication through UART.

### Communication Timeout

A communication timeout of 500 ms was implemented on the pedestrian controller to return the pedestrian traffic light to red if valid permission messages are no longer received.

### Finite State Machine

The traffic light sequence was implemented using a finite state machine to provide defined operating states and controlled transitions between vehicle and pedestrian phases.

## 15. Design Limitations

- Ultrasonic measurements depend on the position, orientation and surface of the reflecting object.
- A single ultrasonic sensor provides limited coverage of the crossing area.
- Pedestrian requests are transmitted without a dedicated acknowledgement mechanism.
- The ultrasonic echo measurement uses a bounded blocking function.
- The system is a laboratory prototype and is not designed for deployment in real traffic infrastructure.

## 16. Conclusion

Task 6 extends the conventional traffic light system through sensor-based pedestrian detection and ultrasonic distance measurement.

The implementation combines two microcontrollers, UART communication, sensor integration and a finite state machine to coordinate vehicle and pedestrian traffic.

The system prevents pedestrian crossing when an object is detected within the defined distance threshold or when a valid ultrasonic measurement is unavailable.

The physical prototype was successfully implemented and tested.

This implementation provides the foundation for Task 7, which introduces ultrasonic speed measurement and additional speed-dependent crossing restrictions.

---

**University:** Hochschule Hamm-Lippstadt  
**Degree Programme:** Electronics Engineering  
**Module:** Embedded Systems  
**Project:** Arduino Traffic Light Control System  
**Task:** 6 – Smart Traffic Light System  
**Implementation:** Physical hardware  
**Programming Language:** C++  
**Development Environment:** Arduino IDE  
**Communication Protocol:** UART# Task 6 – Smart Traffic Light System

**Embedded Systems Laboratory | Hochschule Hamm-Lippstadt**

## 1. Objective

The objective of Task 6 is to extend the existing two-microcontroller traffic light system by replacing the pedestrian push button with an infrared sensor and integrating an ultrasonic sensor to determine whether the pedestrian crossing is clear.

The pedestrian traffic light must remain red whenever a vehicle is detected within 50 cm of the ultrasonic sensor.

## 2. Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Uno | 2 |
| HC-SR04 ultrasonic sensor | 1 |
| IR obstacle detection sensor | 1 |
| Red LED | 2 |
| Yellow LED | 1 |
| Green LED | 2 |
| 220–330 Ω resistor | 5 |
| Breadboards | 2 |
| Jumper wires | As required |
| USB cables | 2 |

## 3. System Architecture

The system consists of two Arduino Uno microcontrollers communicating through UART.

### Arduino 1 – Car Controller

- Controls the vehicle traffic lights.
- Measures distance using the ultrasonic sensor.
- Executes the traffic light state machine.
- Determines whether pedestrian crossing is permitted.
- Transmits crossing permission to Arduino 2.

### Arduino 2 – Pedestrian Controller

- Detects pedestrians using the IR sensor.
- Transmits pedestrian crossing requests.
- Receives crossing permission from Arduino 1.
- Controls the pedestrian traffic lights.

## 4. Pin Assignments

| Component | Arduino 1 | Arduino 2 |
|---|---|---|
| Car red LED | D9 | — |
| Car yellow LED | D7 | — |
| Car green LED | D5 | — |
| Pedestrian red LED | — | D10 |
| Pedestrian green LED | — | D5 |
| Ultrasonic TRIG | D11 | — |
| Ultrasonic ECHO | D12 | — |
| IR sensor signal | — | D8 |
| UART RX | D2 | D2 |
| UART TX | D3 | D3 |

### UART Connections

| Arduino 1 | Arduino 2 |
|---|---|
| D2 (RX) | D3 (TX) |
| D3 (TX) | D2 (RX) |
| GND | GND |

Both sensors receive 5 V and GND from their respective Arduino boards. Each LED is connected through an individual current-limiting resistor.

Both Arduino boards are powered separately through USB and share a common ground.

## 5. Wiring Diagram

![Wiring Diagram](./Wiring_Diagram%281%29.svg)

## 6. Ultrasonic Distance Measurement

The HC-SR04 ultrasonic sensor measures the distance between the sensor and a reflecting object.

A trigger pulse of 10 microseconds initiates the measurement. The duration of the returning echo pulse is used to calculate the distance.

$$
d = \frac{t \cdot c}{2}
$$

Where:

- $d$ = measured distance
- $t$ = echo pulse duration
- $c$ = speed of sound

Using centimetres and microseconds:

$$
d = \frac{t \cdot 0.0343}{2}
$$

The division by two accounts for the outgoing and returning ultrasonic pulse.

Distance measurements are performed every 100 ms.

| Measured Distance | Crossing Condition |
|---|---|
| Greater than 50 cm | Crossing may be permitted |
| 50 cm or less | Crossing blocked |
| No valid echo | Crossing blocked |

## 7. IR Sensor Operation

The IR sensor replaces the conventional pedestrian push button.

When a pedestrian is detected, Arduino 2 sends a crossing request to Arduino 1.

The implementation uses an active-LOW sensor configuration:

| Sensor Output | Meaning |
|---|---|
| LOW (0) | Pedestrian detected |
| HIGH (1) | No pedestrian detected |

A crossing request is generated when the detection state changes from inactive to active. This prevents continuous transmission of crossing requests while the pedestrian remains in front of the sensor.

## 8. State Machine

The vehicle controller uses a finite state machine to coordinate vehicle and pedestrian traffic.

| State | Description | Transition |
|---|---|---|
| CAR_GREEN | Vehicle green, pedestrian red | Pedestrian request received |
| CAR_YELLOW | Vehicle yellow, pedestrian red | After 2 seconds |
| WAIT_CLEAR | Both traffic lights red | Distance > 50 cm and minimum 1 second elapsed |
| PED_GREEN | Vehicle red, pedestrian green | After 5 seconds or unsafe distance |
| ALL_RED | Both traffic lights red | After 1.5 seconds |

After the ALL_RED state, the system returns to CAR_GREEN.

The additional all-red interval provides a separation between pedestrian crossing and the resumption of vehicle traffic.

### State Machine Diagram

![State Machine Diagram](./State_Machine%281%29.svg)

## 9. UART Communication

Communication between the two Arduino boards is implemented using the SoftwareSerial library at a baud rate of 9600.

| Character | Sender | Receiver | Function |
|---|---|---|---|
| R | Arduino 2 | Arduino 1 | Pedestrian crossing request |
| G | Arduino 1 | Arduino 2 | Crossing permitted |
| S | Arduino 1 | Arduino 2 | Crossing prohibited |

Arduino 1 transmits crossing permission every 100 ms.

If Arduino 2 does not receive a valid permission message for more than 500 ms, the pedestrian traffic light returns to red.

This timeout mechanism prevents the pedestrian controller from indefinitely retaining crossing permission following a communication interruption.

### Sequence Diagram

![Sequence Diagram](./Sequence_Diagram%281%29.svg)

## 10. Software Structure

The software is implemented in C++ using the Arduino framework.

The implementation separates sensor measurements, traffic light control, state transitions and UART communication into logical functions.

Timing is implemented using the millis() function, allowing the controllers to perform sensor measurements and communication without long blocking delays during traffic light transitions.

The following module diagram represents the software architecture and the responsibilities of both controllers. The implementation uses procedural C++ rather than custom C++ classes.

### Class / Module Diagram

![Class Diagram](./Class_Diagram%281%29.svg)

## 11. Hardware Testing

The system was developed and tested in multiple stages:

1. Individual testing of the vehicle traffic LEDs.
2. Individual testing of the pedestrian traffic LEDs.
3. Testing of the IR sensor using the Serial Monitor.
4. Testing of ultrasonic distance measurements.
5. Integration of both Arduino controllers through UART.
6. Integration of the sensor-based pedestrian crossing logic.
7. Testing of the complete hardware system.

The individual LED and sensor tests were completed successfully, followed by successful operation of the integrated Task 6 prototype.

### Functional Test Conditions

| Test Condition | Expected Behaviour |
|---|---|
| No pedestrian detected | Vehicle green, pedestrian red |
| Pedestrian detected | Vehicle stopping sequence begins |
| Object within 50 cm | Pedestrian crossing blocked |
| Object beyond 50 cm | Crossing permitted after vehicle traffic stops |
| Invalid ultrasonic measurement | Pedestrian crossing blocked |
| Crossing duration completed | Return to normal traffic operation |
| UART communication interrupted | Pedestrian light returns to red |

Quantitative measurement accuracy and individual transition timings were not recorded separately.

## 12. Hardware Demonstration Videos

The following videos document the physical implementation of Task 6.

### Demonstration 01

[Watch Hardware Demonstration 01](./Task_6_Demo_01.mp4)

### Demonstration 02

[Watch Hardware Demonstration 02](./Task_6_Demo_02.mp4)

## 13. Source Code

The complete Arduino programs are available below:

| File | Description |
|---|---|
| [Arduino 1 – Car Controller](./Arduino_1_Car_Controller.ino) | Vehicle traffic control, ultrasonic distance measurement, state machine and UART communication |
| [Arduino 2 – Pedestrian Controller](./Arduino_2_Pedestrian_Controller.ino) | IR sensor detection, pedestrian traffic control and UART communication |

## 14. Design Decisions

### Sensor-Based Pedestrian Detection

The conventional push button was replaced with an IR sensor to enable contactless pedestrian detection.

### Distance-Based Crossing Permission

A distance threshold of 50 cm was implemented to prevent pedestrian crossing when a vehicle is detected within the crossing area.

### Distributed Control Architecture

Two separate microcontrollers were retained to divide vehicle and pedestrian control responsibilities and demonstrate inter-microcontroller communication through UART.

### Communication Timeout

A communication timeout of 500 ms was implemented on the pedestrian controller to return the pedestrian traffic light to red if valid permission messages are no longer received.

### Finite State Machine

The traffic light sequence was implemented using a finite state machine to provide defined operating states and controlled transitions between vehicle and pedestrian phases.

## 15. Design Limitations

- Ultrasonic measurements depend on the position, orientation and surface of the reflecting object.
- A single ultrasonic sensor provides limited coverage of the crossing area.
- Pedestrian requests are transmitted without a dedicated acknowledgement mechanism.
- The ultrasonic echo measurement uses a bounded blocking function.
- The system is a laboratory prototype and is not designed for deployment in real traffic infrastructure.

## 16. Conclusion

Task 6 extends the conventional traffic light system through sensor-based pedestrian detection and ultrasonic distance measurement.

The implementation combines two microcontrollers, UART communication, sensor integration and a finite state machine to coordinate vehicle and pedestrian traffic.

The system prevents pedestrian crossing when an object is detected within the defined distance threshold or when a valid ultrasonic measurement is unavailable.

The physical prototype was successfully implemented and tested.

This implementation provides the foundation for Task 7, which introduces ultrasonic speed measurement and additional speed-dependent crossing restrictions.

---

**University:** Hochschule Hamm-Lippstadt  
**Degree Programme:** Electronics Engineering  
**Module:** Embedded Systems  
**Project:** Arduino Traffic Light Control System  
**Task:** 6 – Smart Traffic Light System  
**Implementation:** Physical hardware  
**Programming Language:** C++  
**Development Environment:** Arduino IDE  
**Communication Protocol:** UART
