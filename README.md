# **CAN_UART**  
> CAN ↔ UART Data Handling using **PIC18F27Q84**

![Microchip](https://img.shields.io/badge/Microcontroller-PIC18F27Q84-red?style=flat-square)
![Language](https://img.shields.io/badge/Language-Embedded%20C-blue?style=flat-square)
![Status](https://img.shields.io/badge/Status-Experimental-yellow?style=flat-square)

---

## 🧩 Overview
This project showcases a **basic CAN-to-UART bridge** built during my early embedded development days.  
It’s a minimal implementation that focuses on understanding **interrupt-driven communication**, **EEPROM data retention**, and **serial data flow** between CAN and UART.

---

## ⚙️ Setup & Tools

| Component | Description |
|------------|-------------|
| **MCU** | PIC18F27Q84 |
| **CAN Interface** | USB-CAN Tool A *(works decently — not super accurate but good enough)* |
| **UART Interface** | USB-TTL converter from Silicon Labs |
| **Toolchain** | MPLAB X + MCC |

---

## 🔧 Features (or stuff that’s going on)
- **UART and CAN interrupts** for real-time data handling  
- **EEPROM support** — can be used to save baud rate or other configuration values  
- **UART baud rate self-identification** (somehow works — PIC magic?)  
- **Placeholder for UART DMA** (might add later)  

---

## 🗒️ Notes
This repo is a lightweight snapshot of my early embedded experiments.  
A lot of functional code has been **intentionally removed** — this version mainly demonstrates interrupt setup and basic data flow logic.  

---

## 📈 Future Work
- Add UART DMA for higher throughput  
- Integrate proper baud rate detection and handling  
- Improve CAN filtering and message parsing  
- Add debug logs over UART for visibility  

---

## 📸 Possible Additions
- Block diagram of the CAN↔UART communication  
- Example log captures  
- EEPROM map or baud configuration flow  

---

## 🧠 Author
**Abhijit Narayan S**  
*(Written during my early embedded journey — learning, breaking)*  

