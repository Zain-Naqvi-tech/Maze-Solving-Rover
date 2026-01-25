# 🏎️ ESP32 Maze Solving Rover

![Rover Image](<img width="860" height="652" alt="image" src="https://github.com/user-attachments/assets/f8392239-3be3-4a5f-9a15-31d02830a753" />)

##  Description

This project is an autonomous maze-solving rover powered by an **ESP32** and the **AccelStepper** library. Unlike standard Arduino loops, this rover uses **FreeRTOS** to handle multitasking efficiently across the ESP32's dual cores. We assume that the maze closes in on the robot from behind. 

**How it works:**
* **Multitasking:** The code runs three parallel tasks:
    1.  **`moveRobot` (Core 1):** Manages the 4 stepper motors (M1-M4) for smooth movement.
    2.  **`distanceSensing` (Core 0):** Uses an ultrasonic sensor to detect walls. If an object is closer than **30cm**, the robot stops and executes a specific "Turn Right" sequence (adjusting motor targets by +/- 500 steps).
    3.  **`currentSensing` (Core 0):** A safety feature that monitors voltage. If the reading exceeds **2.5V**, it triggers an emergency halt (`robotState = 3`) to protect the hardware.
* **Motor Control:** Uses 4x A4988 drivers configured with `AccelStepper` for acceleration and speed control.

## 🔌 Pinout Connections

Make these connections based on the `main.cpp` definitions:

| Component | Pin (ESP32) |
| :--- | :--- |
| **Ultrasonic Trigger** | 0 |
| **Ultrasonic Echo** | 4 |
| **Current Sensor** | 34 |
| **Motor 1 (Step/Dir)** | 16 / 17 |
| **Motor 2 (Step/Dir)** | 18 / 19 |
| **Motor 3 (Step/Dir)** | 21 / 22 |
| **Motor 4 (Step/Dir)** | 23 / 25 |

---

##  Instructions

Follow these steps to setup and run the rover:

### 1. Download Files
* Download the `main.cpp` file from this repository.

### 2. Make Connections
* **Real Life:** Wire up your ESP32, Stepper Drivers, and Sensors according to the pinout table above.
* **Simulation:** Alternatively, recreate the circuit in **Wokwi** using the same pin definitions.

### 3. Setup VSCode & PlatformIO
* Install **Visual Studio Code**.
* Install the **PlatformIO IDE** extension within VSCode.
* Create a new project and select your specific ESP32 board.

### 4. Install Libraries
* Open the `platform.ini` file in your project.
* Add the following line to install the required library:
    ```ini
    lib_deps = waspinator/AccelStepper
    ```

### 5. RUN
* Click the **Upload** arrow in PlatformIO to flash the code to your ESP32.
* The rover will start the "Multi-Stepper Test" immediately.
