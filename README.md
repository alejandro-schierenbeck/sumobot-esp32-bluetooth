# SumoBot: Bluetooth-controlled ESP32 robot

A small sumo robot driven from a phone over Bluetooth Low Energy. Built as a Year 1 team project for EE12001 Design Skills at the University of Bath (2025/26). The robot is remote-controlled, not autonomous.

## What it does
- A phone app made with RemoteXY shows a joystick and a stop button.
- The ESP32 reads the joystick over BLE every 10 ms and turns it into left and right motor speeds (arcade drive: `left = forward + turn`, `right = forward - turn`).
- A circular deadzone of radius 30 around the joystick centre stops the motors creeping when the stick is released.
- Each motor is driven by two PWM pins through an H-bridge. `MotorOut()` sends a negative speed to the second pin, so one value sets both speed and direction.
- The stop button overrides the joystick and cuts both motors.

## Hardware
- ESP32 board (BLE through the ESP32 core)
- Two DC motors on an H-bridge driver, PWM on pins 27/26 (left) and 25/33 (right)
- Phone running the RemoteXY app

## Build
1. Install the Arduino IDE with the ESP32 board package.
2. Install the RemoteXY library from the Library Manager.
3. Open `src/sumobot.ino`, select your ESP32 board and upload.
4. Connect to "Sumo Bot" from the RemoteXY app.

## What I would do next
- Scale the joystick range (-100 to 100) to the full PWM range (0 to 255) and clamp `forward + turn`, which can reach 200.
- Add a failsafe that stops the motors if the Bluetooth link drops.
- Add sensors (line and distance) so the robot could fight on its own.

## Team
Built as a team project for EE12001 Design Skills.
