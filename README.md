Dual Microcontroller-Based Door Locker Security System 🔐
This project implements a secure smart door lock system using two ATmega32 microcontrollers:
HMI_ECU (Human-Machine Interface) and Control_ECU.
The system uses UART communication, external EEPROM, and various hardware components such as a PIR motion sensor, H-bridge motor driver, and a buzzer to provide a robust, password-protected door access control mechanism.

🎯 Objective
To build a reliable, real-time, password-protected door access control system with motion sensing and alarm features using layered software architecture.

🧠 System Features
🔑 Password Authentication: Secure login with password stored in external EEPROM.

📟 LCD + Keypad Interface: For user input and feedback.

🧩 UART Communication: Between HMI_ECU and Control_ECU.

🧠 EEPROM Storage: For persistent password storage.

🚪 Motorized Door Control: Controlled via H-bridge and PWM.

🚨 Buzzer Alerts: Alarm on unauthorized access.

👀 PIR Sensor: Detects human motion for intelligent door control.

🔁 Password Management: Ability to change passwords after verification.

🔒 Security Lockout: System locks for 1 minute after 3 incorrect attempts.

⚙️ Hardware Components
HMI_ECU:
2x16 LCD (8-bit mode)
4x4 Keypad
UART TX/RX for communication

Control_ECU:
External EEPROM via I2C
DC Motor + H-Bridge driver (for door)
PIR Motion Sensor
Buzzer
UART TX/RX for communication

🧰 Software Architecture
Platform: ATmega32, 8 MHz
Modular Layers: HMI_ECU and Control_ECU drivers

Custom Drivers:
GPIO
UART
LCD
Keypad
EEPROM (I2C)
Timer (Interrupt + Callbacks)
PWM (Timer0)
PIR Sensor
DC Motor
Buzzer

🧪 Functional Steps
Password Setup: User sets and confirms a 5-digit password.

Main Menu: Choose between "Open Door" or "Change Password".

Door Unlock: Valid password unlocks the door. PIR detects motion and delays re-locking.

Change Password: Requires current password, then allows setting a new one.

Security: After 3 failed attempts, system locks and activates buzzer for 1 minute.

🛠️ Developed With
Eclipse for embedded development.
Proteus for circuit simulation.
AVR-GCC toolchain.
Custom-built drivers.

👤 Author
Kerollos Wagih Hares
Embedded Systems Engineer
