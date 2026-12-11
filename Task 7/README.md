# Task 7 – Ultrasonic Speedometer

**Embedded Systems Laboratory | Hochschule Hamm-Lippstadt**

## 1. Objective

Task 7 extends the sensor-based traffic light system developed in Task 6 by introducing ultrasonic speed measurement.

The existing HC-SR04 ultrasonic sensor is used to calculate the approaching speed of an object from consecutive distance measurements.

Three additional LEDs indicate the measured speed category. The pedestrian crossing permission is extended to consider both the distance and approaching speed of a vehicle.

## 2. Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Uno | 2 |
| HC-SR04 ultrasonic sensor | 1 |
| IR obstacle detection sensor | 1 |
| Red LED | 3 |
| Yellow LED | 2 |
| Green LED | 3 |
| 220–330 Ω resistor | 8 |
| Breadboards | 2 |
| Jumper wires | As required |
| USB cables | 2 |

Compared with Task 6, three additional LEDs and three current-limiting resistors are required.

No additional speed sensor is necessary.

## 3. System Architecture

The distributed control architecture from Task 6 is retained.

### Arduino 1 – Car Controller

- Controls the vehicle traffic lights.
- Measures distance using the ultrasonic sensor.
- Calculates approaching speed from consecutive distance measurements.
- Applies a moving average to reduce measurement fluctuations.
- Controls the three speed indicator LEDs.
- Evaluates distance and speed conditions.
- Executes the traffic light state machine.
- Transmits pedestrian crossing permission through UART.

### Arduino 2 – Pedestrian Controller

- Detects pedestrians using the IR sensor.
- Transmits crossing requests through UART.
- Receives crossing permission from Arduino 1.
- Controls the pedestrian traffic lights.
- Returns the pedestrian light to red following a communication timeout.

The pedestrian controller remains unchanged from Task 6.

## 4. Pin Assignments

| Component | Arduino 1 | Arduino 2 |
|---|---|---|
| Car red LED | D9 | — |
| Car yellow LED | D7 | — |
| Car green LED | D5 | — |
| Speed green LED | D4 | — |
| Speed yellow LED | D6 | — |
| Speed red LED | D8 | — |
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

Both Arduino boards are powered separately through USB and share a common ground.

Each LED is connected through an individual current-limiting resistor.

Both sensors receive 5 V and GND from their respective Arduino boards.

## 5. Wiring Diagram

![Wiring Diagram](./Wiring_Diagram.svg)

## 6. Ultrasonic Distance Measurement

The HC-SR04 sensor transmits an ultrasonic pulse and measures the duration of the returning echo.

The distance is calculated using:

$$
d = \frac{t \cdot c}{2}
$$

Where:

- $d$ = distance to the reflecting object
- $t$ = echo pulse duration
- $c$ = speed of sound

Using centimetres and microseconds:

$$
d = \frac{t \cdot 0.0343}{2}
$$

Distance measurements are scheduled every 100 ms.

The actual elapsed time between consecutive measurements is used for speed calculation.

## 7. Speed Calculation

The approaching speed is calculated from the difference between two consecutive distance measurements.

$$
v = \frac{d_1-d_2}{t_2-t_1}
$$

Where:

- $d_1$ = previous distance measurement
- $d_2$ = current distance measurement
- $t_1$ = previous measurement time
- $t_2$ = current measurement time
- $v$ = approaching speed in cm/s

### Calculation Example

Assume the following distance measurements:

| Parameter | Value |
|---|---:|
| Previous distance | 80 cm |
| Current distance | 76 cm |
| Measurement interval | 0.1 s |

The calculated speed is:

$$
v = \frac{80-76}{0.1}
$$

$$
v = 40 \text{ cm/s}
$$

This is a theoretical calculation example, not a recorded hardware measurement.

A decreasing distance indicates an approaching object, while an increasing distance indicates an object moving away from the sensor.

## 8. Moving Average Filter

Small fluctuations in consecutive ultrasonic distance measurements can produce significant variations in the calculated speed.

To reduce these fluctuations, a moving average filter is implemented.

$$
v_{\mathrm{avg}} =
\frac{1}{N}\sum_{i=1}^{N}v_i
$$

The original laboratory instructions suggest averaging the last five speed measurements.

During hardware development, the averaging window was increased to eight measurements to improve the stability of the speed indication.

The implementation stores consecutive signed speed measurements in a circular buffer. Once the buffer is full, the oldest measurement is replaced by the newest measurement.

Negative and positive measurement variations can therefore partially cancel each other before the averaged approaching speed is limited to zero.

### Filter Characteristics

| Parameter | Value |
|---|---:|
| Nominal sampling interval | 100 ms |
| Averaging window | 8 samples |
| Approximate averaging duration | 800 ms |

The larger averaging window improves stability at the cost of slower response to changes in speed.

If a valid ultrasonic echo is unavailable, the speed estimator is reset.

## 9. Speed Indicator LEDs

Three additional LEDs indicate the approaching speed category.

### Original Laboratory Requirements

| LED | Speed Range |
|---|---|
| Green | Below 20 cm/s |
| Yellow | 20–30 cm/s |
| Red | Above 30 cm/s |

### Modified Hardware Demonstration Configuration

During hardware testing, the narrow yellow speed range made intermediate speed indications difficult to reproduce consistently through manual object movement.

The yellow range was therefore widened for the demonstration.

| LED | Implemented Speed Range |
|---|---|
| Green | Below 20 cm/s |
| Yellow | 20–60 cm/s |
| Red | Above 60 cm/s |

This modification makes the intermediate speed category easier to demonstrate.

The modified thresholds represent an experimental configuration and differ from the original laboratory specification.

### Configurable Parameters

The speed thresholds and crossing distance are defined as constants in the Arduino 1 program.

| Parameter | Demonstration Value |
|---|---:|
| greenLimit | 20.0 cm/s |
| redLimit | 60.0 cm/s |
| safeDistance | 50.0 cm |
| samples | 8 |

To restore the original laboratory speed thresholds, the redLimit parameter can be changed from 60.0 to 30.0.

## 10. Pedestrian Crossing Logic

The pedestrian crossing logic from Task 6 is extended by incorporating the calculated approaching speed.

Crossing permission requires all of the following conditions:

- A pedestrian crossing request has been received.
- Vehicle traffic has been stopped.
- The minimum clearance interval has elapsed.
- The measured distance is greater than 50 cm.
- A valid speed measurement is available.
- The averaged approaching speed does not exceed the configured red speed threshold.

### Crossing Conditions

| Distance | Speed Condition | Crossing Status |
|---|---|---|
| Greater than 50 cm | Within configured limit | Eligible |
| Greater than 50 cm | Above configured limit | Blocked |
| 50 cm or less | Any speed | Blocked |
| Invalid distance | Any speed | Blocked |
| Any distance | Invalid speed | Blocked |

The pedestrian light remains red whenever the speed indicator is red.

If an unsafe distance or speed condition occurs during the pedestrian green phase, crossing permission is withdrawn.

## 11. State Machine

The finite state machine from Task 6 is retained, with an additional speed-dependent crossing condition.

| State | Description | Transition |
|---|---|---|
| CAR_GREEN | Vehicle green, pedestrian red | Pedestrian request received |
| CAR_YELLOW | Vehicle yellow, pedestrian red | After 2 seconds |
| WAIT_CLEAR | Both traffic lights red | Valid distance and speed conditions, minimum 1 second elapsed |
| PED_GREEN | Vehicle red, pedestrian green | After 5 seconds or unsafe sensor condition |
| ALL_RED | Both traffic lights red | After 1.5 seconds |

The system returns to CAR_GREEN after the ALL_RED state.

### State Machine Diagram

![State Machine Diagram](./State_Machine.svg)

## 12. UART Communication

Communication between the two Arduino boards is implemented using the SoftwareSerial library at 9600 baud.

| Character | Sender | Receiver | Function |
|---|---|---|---|
| R | Arduino 2 | Arduino 1 | Pedestrian crossing request |
| G | Arduino 1 | Arduino 2 | Crossing permitted |
| S | Arduino 1 | Arduino 2 | Crossing prohibited |

Arduino 1 transmits crossing permission every 100 ms.

If Arduino 2 does not receive a valid permission message for more than 500 ms, the pedestrian traffic light returns to red.

The UART protocol remains unchanged from Task 6.

### Sequence Diagram

![Sequence Diagram](./Sequence_Diagram.svg)

## 13. Software Structure

The software is implemented in C++ using the Arduino framework.

The vehicle controller separates distance measurement, speed estimation, LED control, state transitions and communication into logical functions.

### Main Functions

| Function | Responsibility |
|---|---|
| measureDistance() | Measures ultrasonic echo duration and calculates distance |
| updateSpeed() | Calculates and averages speed measurements and controls the speed LEDs |
| carLights() | Controls the vehicle traffic lights |
| changeState() | Updates the active state and its starting time |
| setup() | Initializes pins and communication interfaces |
| loop() | Coordinates measurements, communication and state transitions |

The implementation uses procedural C++ rather than custom C++ classes.

### Class / Module Diagram

![Class Diagram](./Class_Diagram.svg)

## 14. Serial Monitor Output

The Arduino 1 controller prints distance, averaged speed and the active speed category to the Serial Monitor.

Example output format:

    Distance: 100.00 cm | Speed: 0.00 cm/s | GREEN
    Distance: 90.00 cm | Speed: 40.00 cm/s | YELLOW
    Distance: 70.00 cm | Speed: 80.00 cm/s | RED

These values illustrate the output format and are not recorded experimental measurements.

The Serial Monitor operates at 9600 baud.

If an ultrasonic echo is unavailable, the distance and speed are reported as unavailable.

## 15. Hardware Testing

The Task 7 prototype was implemented using physical Arduino hardware.

Testing involved moving a reflecting object towards the ultrasonic sensor at different speeds and observing the corresponding speed indicator LEDs.

The existing pedestrian crossing functionality was retained.

### Functional Test Conditions

| Test Condition | Expected Behaviour |
|---|---|
| Stationary object | Green speed indicator |
| Approaching speed below 20 cm/s | Green speed indicator |
| Approaching speed between 20 and 60 cm/s | Yellow speed indicator |
| Approaching speed above 60 cm/s | Red speed indicator |
| Object within 50 cm | Pedestrian crossing blocked |
| Speed above configured red threshold | Pedestrian crossing blocked |
| Valid distance and acceptable speed | Crossing eligible after vehicle traffic stops |
| Invalid ultrasonic echo | Crossing blocked |
| UART communication interrupted | Pedestrian light returns to red |

### Observed Development Issue

During initial hardware testing, the speed indication frequently transitioned directly from green to red.

The intermediate yellow speed range was difficult to reproduce through manual movement of the reflecting object.

The speed thresholds and averaging window were subsequently adjusted to improve the visibility of the intermediate speed category.

The physical prototype was completed and demonstration videos were recorded.

Quantitative speed accuracy, filter response time and individual test-case results were not independently recorded.

## 16. Hardware Demonstration Videos

The following videos document the physical implementation of Task 7.

### Demonstration 01

[Watch Hardware Demonstration 01](./Task_7_Demo_01.mp4)

### Demonstration 02

[Watch Hardware Demonstration 02](./Task_7_Demo_02.mp4)

## 17. Source Code

The complete Arduino programs are available below.

| File | Description |
|---|---|
| [Arduino 1 – Car Controller](./Arduino_1_Car_Controller.ino) | Distance measurement, speed estimation, moving average filter, speed indicators, state machine and UART communication |
| [Arduino 2 – Pedestrian Controller](./Arduino_2_Pedestrian_Controller.ino) | IR detection, pedestrian traffic control and UART communication |

## 18. Design Decisions

### Reuse of the Ultrasonic Sensor

The existing HC-SR04 sensor was reused for speed estimation, avoiding the need for an additional sensor.

### Moving Average Filter

A moving average was implemented to reduce fluctuations caused by ultrasonic measurement variations.

### Configurable Speed Thresholds

The speed thresholds were defined as constants to allow adjustments without modifying the main control logic.

### Distributed Control Architecture

The existing two-microcontroller architecture was retained. All speed calculations are performed by Arduino 1, while Arduino 2 continues to handle pedestrian detection and crossing indication.

### Combined Distance and Speed Evaluation

Pedestrian crossing permission is determined using both distance and speed information rather than distance alone.

### Invalid Measurement Handling

Invalid ultrasonic measurements reset the speed estimator and prevent pedestrian crossing permission.

## 19. Design Limitations

- Ultrasonic measurements depend on the orientation, position and surface of the reflecting object.
- Small distance measurement errors can produce significant speed estimation errors.
- Moving average filtering introduces a delay when detecting rapid changes in speed.
- The sensor measures motion along its measurement direction rather than complete vehicle velocity.
- A single ultrasonic sensor provides limited coverage of the crossing area.
- The modified demonstration thresholds differ from the original laboratory requirements.
- Pedestrian requests are transmitted without a dedicated acknowledgement mechanism.
- The system is a laboratory prototype and is not designed for deployment in real traffic infrastructure.

## 20. Conclusion

Task 7 extends the sensor-based traffic light system through ultrasonic speed estimation and additional speed-dependent crossing restrictions.

The implementation combines consecutive distance measurements, numerical speed calculation, moving average filtering, LED indication and UART communication.

The pedestrian crossing logic evaluates both the measured distance and approaching speed before granting crossing permission.

The physical prototype was implemented and demonstration videos were recorded.

The project demonstrates the integration of sensor data processing and finite state machine control in a distributed embedded system.

This implementation provides the foundation for Task 8, which extends the system to a T-intersection.

---

**University:** Hochschule Hamm-Lippstadt  
**Degree Programme:** Electronics Engineering  
**Module:** Embedded Systems  
**Project:** Arduino Traffic Light Control System  
**Task:** 7 – Ultrasonic Speedometer  
**Implementation:** Physical hardware  
**Programming Language:** C++  
**Development Environment:** Arduino IDE  
**Communication Protocol:** UART
