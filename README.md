<div align="center">
  <h1>🛡️ C++ Intrusion Detection and Prevention System (IDPS)</h1>
  <p>A lightweight, rule-based Network Traffic Analyzer and IDPS Simulator written in C++.</p>

  [![Language: C++](https://img.shields.io/badge/Language-C++-blue.svg)]()
  [![Build: Make](https://img.shields.io/badge/Build-Make-green.svg)]()
  [![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
</div>

---

> [!TIP]
> **Academic Project**
> This repository contains a semester project demonstrating core defensive security principles by simulating an Intrusion Detection and Prevention System. It matches simulated network traffic against a defined ruleset and logs the appropriate actions.

## 📖 Table of Contents
- [About the Project](#about-the-project)
- [Features](#features)
- [Repository Structure](#repository-structure)
- [Getting Started](#getting-started)
- [Usage](#usage)
- [License](#license)

## 🕵️‍♂️ About the Project

Intrusion Detection and Prevention Systems (IDPS) are critical components of network security. They monitor network traffic for suspicious activities and known threats. This project is a C++ simulator that implements the core logic of a signature-based IDPS. 

It reads a set of predefined security rules (signatures) and compares them against a log of incoming network traffic. If a packet matches a rule (based on Protocol, Source/Destination IP, and Ports), the system logs the configured action (e.g., ALERT, DROP, PASS).

## ✨ Features

- **Rule-Based Matching**: Matches traffic using fields such as `src_ip`, `dst_ip`, `src_port`, `dst_port`, and `protocol`.
- **Wildcard Support**: Uses `any` keywords in rules to match any IP or Port.
- **Automated Logging**: Generates a detailed `result.txt` file outlining which traffic was flagged and what action was taken.
- **Modular Design**: Cleanly separated C++ headers and implementation files.

## 📂 Repository Structure

- `idps.cpp` / `idps.h`: The core logic engine for parsing rules, parsing traffic, and matching logic.
- `idpsmain.cpp`: The main entry point of the application.
- `rules.txt`: The database of IDPS signatures.
- `traffic.txt`: The simulated network traffic logs.
- `result.txt`: Output file generated after analysis.
- `IDPS Report.pdf`: The detailed project report documenting the design and implementation.
- `Makefile`: Build script for easy compilation.

## 🚀 Getting Started

### Prerequisites
You will need a C++ compiler (like `g++`) and `make` installed on your system.
*   **Windows**: Install MinGW-w64 or use Windows Subsystem for Linux (WSL).
*   **Linux/Mac**: `sudo apt install build-essential` or install Xcode Command Line Tools.

### Installation & Build
1. Clone the repository:
   ```bash
   git clone https://github.com/your-username/IDPS-Simulator.git
   cd IDPS-Simulator
   ```
2. Compile the project using the provided Makefile:
   ```bash
   make
   ```
   This will generate an executable named `idps_simulator`.

## 🎮 Usage

Once compiled, run the simulator:

```bash
# On Linux/Mac:
./idps_simulator

# On Windows:
.\idps_simulator.exe
```

The program will automatically read `rules.txt` and `traffic.txt`, perform the analysis, and output the findings to `result.txt`.

### Customizing Rules
You can edit `rules.txt` to add your own custom signatures. The format is:
`ACTION PROTOCOL SRC_IP SRC_PORT DST_IP DST_PORT MSG SID`
*(e.g., `alert tcp any any 192.168.1.100 80 "Suspicious HTTP Traffic" 1001`)*

## 📝 License

Distributed under the MIT License. See `LICENSE` for more information.
