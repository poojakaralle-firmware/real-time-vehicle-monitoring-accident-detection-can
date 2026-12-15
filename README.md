## Table of Contents

1. [Overview](#overview)
2. [Features](#features)
3. [System Architecture](#system-architecture)
4. [Hardware Requirements](#hardware-requirements)
5. [Software Requirements](#software-requirements)
6. [Hardware Connections](#hardware-connections)
7. [How It Works](#how-it-works)
8. [CAN Nodes](#can-nodes)
9. [I2C Communication](#i2c-communication)
10. [Accelerometer](#accelerometer)
11. [Getting Started – Technical Hardware Operation](#getting-started--technical-hardware-operation)

# Real-Time Vehicle Monitoring and Accident Detection Using CAN

## 1. Overview

The **Real-Time Vehicle Monitoring and Accident Detection System** is an embedded automotive project developed using LPC2129 ARM7 microcontrollers and CAN (Controller Area Network) communication.

The system monitors important vehicle parameters such as fuel level, turn indicators and acceleration. Multiple microcontroller nodes communicate through the CAN bus to exchange vehicle information. An MMA7660 accelerometer interfaces with the controller through I2C to provide acceleration data for accident detection.

The project demonstrates multi-node CAN communication, ADC-based sensor interfacing, I2C communication, external interrupts and LCD interfacing using Embedded C.

## 2. Features

- Multi-node communication using CAN protocol.
- Real-time fuel-level monitoring using ADC.
- Left and right indicator control.
- Accelerometer interfacing using I2C.
- Acceleration monitoring for accident detection.
- LCD-based vehicle information display.
- Interrupt-based event handling.
- CAN message transmission and reception using LPC2129.

## 3. System Architecture

The system consists of three CAN nodes connected through a common CAN bus.

- **Main Node:** Coordinates vehicle monitoring operations and handles communication between nodes.
- **Indicator Node:** Controls left and right turn indicators based on received CAN messages.
- **Fuel Node:** Reads the fuel-level input through ADC and transmits fuel information over CAN.

The MMA7660 accelerometer provides acceleration data through the I2C interface for accident-related monitoring.

### System Block Diagram

![CAN System Architecture](hardware/can_system_architecture.png)

## 4. Hardware Requirements

| Component | Description |
|---|---|
| LPC2129 ARM7 | Main embedded microcontroller |
| MCP2551 | CAN bus transceiver |
| MMA7660 | 3-axis accelerometer |
| LCD | Vehicle information display |
| LEDs | Left and right indicator outputs |
| Fuel-level sensor / analog input | Fuel-level measurement |
| CAN bus connections | Communication between nodes |
| Power supply | Regulated supply for the hardware |

## 5. Software Requirements

| Software / Language | Purpose |
|---|---|
| Embedded C | Firmware development |
| Keil µVision | Code development and compilation |
| Flash Magic | Programming the microcontroller |
| LPC2129 peripheral libraries / register definitions | Hardware peripheral configuration |

## 6. Hardware Connections

The following table summarizes the project interfaces. GPIO assignments marked as requiring verification must be confirmed against the final application source code and circuit schematic.

| LPC2129 Pin / Interface | Connected Component | Component Pin / Interface | Purpose |
|---|---|---|---|
| P0.24 | MCP2551 | TXD | CAN transmission |
| P0.25 | MCP2551 | RXD | CAN reception |
| CAN controller | MCP2551 | CANH, CANL | Differential CAN bus communication |
| P0.2 | MMA7660 | SDA | I2C data |
| P0.3 | MMA7660 | SCL | I2C clock |
| P0.28 (AD1.1) | Fuel-level analog input | Analog output | Fuel-level measurement |
| P0.1 (EINT0) | External interrupt input | Signal input | External event detection |
| P0.7 (EINT2) | External interrupt input | Signal input | External event detection |
| GPIO (verify in source) | Left indicator LED | Control connection | Left indicator control |
| GPIO (verify in source) | Right indicator LED | Control connection | Right indicator control |
| GPIO (verify in source) | LCD | RS, EN, data | Display interface |
| GND | External components | GND | Common ground |

**Note:** P0.25 is configured as CAN1 receiver in the CAN driver. Confirm the remaining pin assignments and physical package pin numbers using the final schematic. Use appropriate supply voltages and CAN bus termination according to the component datasheets.

## 7. How It Works

The system operates through sensor data acquisition, CAN communication and output control.

1. **Initialization:** The LPC2129 microcontrollers initialize their required peripherals, including CAN, GPIO, ADC, I2C and LCD interfaces.
2. **Fuel Monitoring:** The fuel node reads the analog fuel-level signal using the ADC peripheral and converts it into a digital value.
3. **CAN Transmission:** The fuel information is packed into a CAN frame and transmitted through the MCP2551 transceiver.
4. **CAN Reception:** The receiving node checks the CAN receive buffer, reads the received identifier and data, and processes the message.
5. **Indicator Control:** The indicator node processes received commands and controls the corresponding left or right indicator output.
6. **Acceleration Monitoring:** The LPC2129 communicates with the MMA7660 accelerometer through I2C and reads acceleration data.
7. **Accident Monitoring:** The acceleration readings are used by the application logic to identify conditions associated with a possible accident.
8. **LCD Display:** Vehicle monitoring information is displayed on the LCD.

## 8. CAN Nodes

The project uses multiple LPC2129-based nodes communicating through the CAN bus.

### 8.1 Main Node

- Coordinates vehicle monitoring operations.
- Handles CAN communication.
- Processes information received from other nodes.
- Supports vehicle status monitoring.

### 8.2 Indicator Node

- Receives indicator commands through CAN.
- Identifies the requested indicator operation.
- Controls the left and right indicator LEDs through GPIO.
- Demonstrates distributed control using CAN communication.

### 8.3 Fuel Node

- Reads the fuel-level analog signal using the ADC peripheral.
- Converts the ADC result into a fuel-level representation.
- Transmits the fuel information through the CAN controller.
- Enables other nodes to receive fuel-monitoring information.

### CAN Communication Configuration

| Parameter | Configuration |
|---|---|
| Controller | LPC2129 CAN1 |
| Transceiver | MCP2551 |
| Peripheral Clock (PCLK) | 15 MHz |
| CAN Bit Rate | 125 kbps |
| Time Quanta | 15 |
| Sample Point | Approximately 70% |
| Acceptance Filter | Bypass mode enabled |

### CAN Frame Handling

The CAN driver uses a structure named `CANF` to store CAN frame information.

It contains:

- **ID:** CAN message identifier.
- **RTR:** Remote Transmission Request bit.
- **DLC:** Data Length Code.
- **FF:** Frame format field.
- **DATA1 and DATA2:** Data payload storage.

The transmission function loads the identifier, frame information and payload into the CAN transmit buffer. The reception function checks the receive-buffer status and extracts the received frame.

The CAN driver uses the LPC2129 CAN registers, including `C1MOD`, `C1BTR`, `C1TID1`, `C1TFI1`, `C1TDA1`, `C1TDB1`, `C1RID`, `C1RFS`, `C1RDA` and `C1RDB`.

## 9. I2C Communication

I2C (Inter-Integrated Circuit) is a synchronous serial communication protocol used to interface the MMA7660 accelerometer with the LPC2129 microcontroller.

### I2C Connections

| LPC2129 Pin | Function | MMA7660 Pin |
|---|---|---|
| P0.2 | SDA0 | SDA |
| P0.3 | SCL0 | SCL |
| GND | Ground | GND |
| Supply | Power | VDD |

### I2C Working Principle

1. The LPC2129 acts as the I2C master.
2. It generates the clock signal on SCL.
3. The master generates a START condition.
4. The sensor address and read/write bit are transmitted.
5. The MMA7660 acknowledges the communication.
6. The master accesses the required sensor registers.
7. Acceleration data is read through SDA.
8. A STOP condition terminates the transaction.

The I2C interface uses SDA for data transfer and SCL for clock synchronization.

## 10. Accelerometer

The MMA7660 is a 3-axis digital accelerometer used to measure acceleration along the X, Y and Z axes.

### Working Principle

- The accelerometer senses changes in acceleration along three axes.
- It provides digital acceleration readings through its internal registers.
- The LPC2129 accesses these registers through I2C communication.
- The application processes the acceleration values to monitor vehicle movement.
- Acceleration changes can be used as inputs to accident-detection logic.

The accelerometer provides motion information that can help identify sudden vehicle movements or impact-related conditions. Actual accident detection depends on the threshold and decision logic implemented in the application firmware.

## 11. Getting Started – Technical Hardware Operation

This section explains the sequence of hardware operation when the system is powered on.

### Step 1: Power Supply

The LPC2129 microcontrollers, CAN transceivers, accelerometer and other external components receive their required regulated power supplies.

### Step 2: Microcontroller Initialization

The LPC2129 initializes the required hardware peripherals:

- GPIO configuration
- CAN controller initialization
- ADC configuration
- I2C configuration
- LCD initialization
- External interrupt configuration

### Step 3: CAN Controller Initialization

The CAN controller enters reset mode during configuration.

The firmware configures the CAN bit timing register (`C1BTR`) for the required communication speed and configures the acceptance filter mode.

After configuration, the controller enters normal operating mode and becomes ready for CAN communication.

### Step 4: Sensor Data Acquisition

The fuel node reads the analog fuel-level input through ADC.

The accelerometer is accessed through I2C to retrieve acceleration readings.

### Step 5: CAN Data Communication

The transmitting node loads the CAN identifier, data length and payload into the CAN transmit buffer.

The CAN controller transmits the frame through the MCP2551 transceiver onto the CAN bus.

The receiving node checks the receive status, reads the message identifier and payload, and processes the received data.

### Step 6: Output Control

Based on the received CAN commands and sensor information, the application controls the indicator LEDs and updates the LCD with vehicle-monitoring information.

### Step 7: Continuous Monitoring

The microcontrollers continue acquiring sensor data, exchanging CAN messages and updating outputs during system operation.

---

## Applications

- Automotive vehicle monitoring systems
- CAN-based distributed embedded systems
- Sensor interfacing and data acquisition
- Vehicle safety and accident-monitoring prototypes
- Embedded communication and control applications

## Learning Outcomes

- ARM7 LPC2129 peripheral programming
- CAN protocol and multi-node communication
- CAN controller register configuration
- MCP2551 transceiver interfacing
- I2C protocol and accelerometer interfacing
- ADC-based analog sensor measurement
- GPIO and external interrupt programming
- Embedded C firmware development

## Author

Pooja Karalle | Electronics and Telecommunication Engineering

**Project:** Real-Time Vehicle Monitoring and Accident Detection Using CAN Bus

**Technologies:** Embedded C | ARM7 | LPC2129 | CAN | I2C | ADC | MCP2551

---

*This repository is intended for educational purposes and to demonstrate embedded systems development and CAN communication.*
