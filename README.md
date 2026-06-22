# Follow-Me Robot Car

A smart Arduino-based **Follow-Me Robot Car** that tracks and follows a person using **three HC-SR04 ultrasonic sensors** and a **PIR motion sensor**. The robot uses an **L298N motor driver** to control two DC motors, allowing smooth navigation, target tracking, distance maintenance, and automatic target reacquisition.

---

## Features

-  Human detection using a PIR sensor
-  3 ultrasonic sensors for directional tracking
-  Smooth curved movement instead of abrupt turning
-  Sharp turns when the target moves significantly off-center
-  Maintains a safe following distance
-  Automatic search mode when the target is lost
-  Stops when no human is detected
-  Serial monitor debugging output

---

## Hardware Requirements

| Component | Quantity |
|------------|----------|
| Arduino Uno | 1 |
| HC-SR04 Ultrasonic Sensor | 3 |
| PIR Motion Sensor | 1 |
| L298N Motor Driver Module | 1 |
| DC Gear Motors | 2 |
| Battery Pack | 1 |

---

## Future Improvements

- PID-based steering control
- Obstacle avoidance
- Camera-based human tracking
