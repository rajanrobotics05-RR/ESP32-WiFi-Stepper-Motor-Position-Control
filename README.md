ESP32 Wi-Fi Stepper Motor Position Control

Rajan Robotics – Vision to Reality

Project Overview

This project demonstrates wireless stepper motor positioning using an ESP32 DevKit V1, 28BYJ-48 stepper motor and ULN2003 driver board.

The ESP32 creates its own Wi-Fi access point and hosts a web dashboard. Users can connect using a smartphone or computer to control the motor's direction, target angle and speed.

The project introduces controlled angular movement and position-based motor operation.

Features

- Wi-Fi-based stepper motor control
- Smartphone-friendly web dashboard
- Clockwise and anticlockwise rotation
- Target angle selection
- Relative angle movement
- Adjustable motor speed
- Stop motor command
- Return to software zero position
- No internet connection required

Hardware Requirements

Component| Quantity
ESP32 DevKit V1| 1
28BYJ-48 5V stepper motor| 1
ULN2003 driver board| 1
Regulated 5V supply| 1
Jumper wires| As required

Pin Connections

ULN2003| ESP32
IN1| GPIO16
IN2| GPIO17
IN3| GPIO18
IN4| GPIO19
GND| Common GND
VCC| External regulated 5V

Connect the motor to the ULN2003 board's motor socket.

The external 5V supply ground and ESP32 ground must be connected together.

Software Requirements

- Arduino IDE
- ESP32 board package
- AccelStepper library

Install the AccelStepper library using Arduino IDE Library Manager.

Wi-Fi Configuration

The ESP32 creates its own Wi-Fi access point.

Parameter| Value
SSID| Rajan_Robotics
Password| RR123456
Dashboard| http://192.168.4.1

How to Use

1. Connect the 28BYJ-48 motor to the ULN2003 driver.
2. Connect ULN2003 IN1–IN4 to ESP32 GPIO16–19.
3. Connect the external 5V supply.
4. Connect the ESP32 and motor supply grounds together.
5. Install the AccelStepper library.
6. Upload the Arduino sketch.
7. Connect your smartphone to Rajan_Robotics.
8. Enter password RR123456.
9. Open http://192.168.4.1.
10. Enter the required movement angle.
11. Select the direction and speed.
12. Press MOVE to operate the motor.

Working Principle

1. ESP32 creates a Wi-Fi access point.
2. A web server hosts the motor control dashboard.
3. The user enters the target angle and speed.
4. The browser sends the command to ESP32.
5. ESP32 calculates the required motor steps.
6. AccelStepper generates the stepping sequence.
7. ULN2003 drives the motor windings.
8. The motor moves towards the requested relative position.

Motor Position Information

The 28BYJ-48 is a geared stepper motor. This project uses an approximate value of 4096 half-steps per output-shaft revolution.

Actual movement may vary slightly because of gearbox tolerances and motor characteristics.

The displayed position is a software estimate, not a measured absolute position. The system does not use a limit switch or encoder.

After power loss or manual shaft movement, the position reference must be re-established.

Applications

- Robotics prototypes
- Camera positioning mechanisms
- Small automation models
- Rotating display platforms
- Educational CNC concepts
- Instrument positioning demonstrations

Learning Outcomes

- Stepper motor fundamentals
- ULN2003 driver interfacing
- ESP32 GPIO programming
- Angular position calculation
- Step and direction concepts
- Wi-Fi Access Point configuration
- Web server development
- Motor speed control
- Robotics and automation fundamentals

Troubleshooting

Motor does not rotate

- Check the motor connector.
- Verify IN1–IN4 wiring.
- Confirm the external 5V supply.
- Check the common ground.

Motor vibrates but does not rotate

- Check the input sequence.
- Confirm the motor and driver are compatible.
- Reduce the requested speed.

Motor loses steps

- Reduce the speed and acceleration.
- Check the power supply.
- Avoid mechanically loading the motor excessively.

Dashboard does not open

- Connect to the Rajan_Robotics Wi-Fi network.
- Confirm the ESP32 has started its access point.
- Open http://192.168.4.1.

Safety Notes

- Do not connect motor windings directly to ESP32 GPIO pins.
- Use the ULN2003 driver board.
- Use a suitable regulated 5V supply.
- Connect all grounds together.
- Keep fingers clear of moving mechanical parts.

Project Information

Project Number: 23
Project Name: ESP32 Wi-Fi Stepper Motor Position Control
Controller: ESP32 DevKit V1
Motor: 28BYJ-48 5V
Driver: ULN2003
Motor GPIO: 16, 17, 18, 19
Organisation: Rajan Robotics
Tagline: Vision to Reality
Registration: UDYAM-TN-27-0023934

License

This project is provided for educational and demonstration purposes. You may adapt it for learning and non-commercial projects with appropriate attribution.

---
![ESP32 Wi-Fi Stepper Motor Position Control - Rajan Robotics](ESP32_WiFi_Stepper_Motor_Position_Control.png)
---

Rajan Robotics – Vision to Reality
