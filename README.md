# real-time-vehicle-monitoring-accident-detection-can
A CAN-based vehicle monitoring and accident detection system using LPC2129 ARM7, MCP2551, and MMA7660 accelerometer. Implements multi-node CAN communication, fuel monitoring using ADC, indicator control, I2C sensor interfacing, and LCD display using Embedded C.

## 1. Project Overview

This project implements a real-time vehicle monitoring and accident detection system using CAN (Controller Area Network) communication.

The system uses multiple microcontroller nodes to monitor vehicle parameters and communicate information through a CAN bus.

The main objective is to improve vehicle safety by monitoring fuel level, indicator status and accident conditions, and transmitting relevant information between different nodes.

## 2. Objectives

- Implement CAN communication between multiple microcontroller nodes.
- Monitor vehicle fuel level using an ADC.
- Control and monitor vehicle indicators.
- Detect accident conditions using an MMA7660 accelerometer.
- Implement I2C communication between the microcontroller and accelerometer.
- Display vehicle information using an LCD.
- Understand real-time embedded communication and interrupt handling.

## Block diagram: 


## 3. Hardware Components

| Component | Purpose |
|---|---|
| LPC2129 ARM7 | Main microcontroller |
| MCP2551 | CAN transceiver |
| MMA7660 | Accelerometer for accident detection |
| ADC | Fuel-level monitoring |
| LCD | Display vehicle information |
| LEDs | Indicator status demonstration |
| CAN Bus | Communication between nodes |
| Power Supply | System power |

## 4. Software and Development Tools

- Embedded C
- Keil uVision
- Flash Magic
- ARM7 LPC2129
- CAN Protocol
- I2C Protocol
- ADC Programming
- Interrupt Programming

## 5. System Architecture

The project consists of three CAN communication nodes:

1. Main Node – Receives and processes vehicle information.
2. Indicator Node – Handles vehicle indicator information.
3. Fuel Node – Monitors fuel level and transmits fuel information.

The nodes communicate using CAN bus through MCP2551 CAN transceivers.

The MMA7660 accelerometer communicates with the microcontroller using I2C to detect accident-related movement.

## 6. Working Principle

### Fuel Monitoring

- The fuel-level input is read through the ADC.
- The ADC value is converted into a percentage.
- Fuel information is transmitted through CAN.
- The receiving node processes the received information.

### Indicator Monitoring

- Indicator commands are communicated through CAN.
- The receiving node processes the commands.
- LEDs demonstrate left and right indicator operations.

### Accident Detection

- The MMA7660 accelerometer measures acceleration.
- The microcontroller reads sensor information through I2C.
- Accident-related conditions are detected based on the programmed logic.
- An accident alert is communicated through the system.

### LCD Display

The LCD displays the relevant vehicle monitoring information received or processed by the system.

## 7. Communication Protocols

### CAN Protocol

CAN is used for communication between the distributed microcontroller nodes.

Key concepts implemented:
- CAN initialization
- CAN bit timing configuration
- CAN message transmission
- CAN message reception
- CAN identifiers
- Acceptance filter configuration

### I2C Protocol

I2C is used for communication between LPC2129 and the MMA7660 accelerometer.

Key concepts:
- START condition
- STOP condition
- Slave addressing
- ACK and NACK
- Data transmission and reception

### ADC

ADC is used to read the analog fuel-level input and convert it into a digital value.

## 8. Microcontroller and Hardware Configuration

- Microcontroller: LPC2129
- CAN transceiver: MCP2551
- CAN controller: On-chip CAN peripheral
- CAN clock configuration: PCLK = 15 MHz
- CAN baud rate: 125 kbps
- I2C clock: 100 kHz
- Accelerometer: MMA7660
- Fuel input: ADC channel AIN1

Refer to the hardware documentation for the complete pin connections.

## 9. Project Applications

- Automotive electronic systems
- Vehicle monitoring systems
- Accident detection systems
- Distributed embedded systems
- CAN-based industrial communication

## 10. Learning Outcomes

Through this project, I gained practical knowledge of:

- ARM7 LPC2129 microcontroller programming.
- CAN communication and message handling.
- I2C protocol implementation.
- ADC interfacing.
- Interrupt handling.
- Sensor interfacing.
- Embedded C programming.
- Multi-node embedded system development.

## 11. Future Enhancements

- GPS-based vehicle location tracking.
- GSM-based emergency notification.
- Cloud-based vehicle monitoring.
- Advanced accident detection algorithms.
- Real-time vehicle diagnostics.

## 12. Repository Structure

- `source_code/` – Embedded C source files.
- `hardware/` – Hardware connections and component information.
- `docs/` – Project documentation and protocol explanations.
- `images/` – Project photographs and diagrams.
- `simulation/` – Simulation files, if available.

## Author

Embedded Systems Engineer | Electronics and Telecommunication Engineering

**Project:** Real-Time Vehicle Monitoring and Accident Detection Using CAN Bus

**Technologies:** Embedded C | ARM7 | LPC2129 | CAN | I2C | ADC | MCP2551

---

*This repository is intended for educational purposes and to demonstrate embedded systems development and CAN communication.*
