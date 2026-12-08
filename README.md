# 🚀 ResourceWatch
### Linux System Resource Monitoring Application

*ResourceWatch* is a Linux-based system resource monitoring application developed as an Operating System Lab project for the CSE-322 course at Metropolitan University.

It provides a graphical interface for monitoring CPU, RAM, disk usage, running processes, and system load. The application also includes bottleneck detection, resource history logging, performance report generation, and resource snapshot comparison.

Built using *C++17, Qt 6, and Linux system interfaces*, ResourceWatch helps users understand system performance and identify potential resource bottlenecks.

---
## 📌 Table of Contents

- [Project Overview](#-project-overview)
- [Project Objectives](#-project-objectives)
- [Project Features](#-project-features)
- [Project Preview](#-project-preview)
- [Technologies Used](#-technologies-used)
- [System Architecture](#-system-architecture)
- [Project Structure](#-project-structure)
- [Installation](#-installation)
- [Build and Run](#-build-and-run)
- [Operating System Concepts](#-operating-system-concepts)
- [Testing and Results](#-testing-and-results)
- [Team Members and Contributions](#-team-members-and-contributions)
- [Limitations](#-limitations)
- [Future Improvements](#-future-improvements)
- [References](#-references)
---
## 📖 Project Overview

ResourceWatch is designed to simplify Linux system resource monitoring by collecting important system information and presenting it through a user-friendly desktop application.

Instead of manually checking different system resources, users can monitor CPU, memory, disk, and process information from a single interface.

The application also analyzes resource utilization to identify potential bottlenecks and stores resource history for basic performance analysis.

### Project Information

| Information | Details |
|---|---|
| Project Name | ResourceWatch |
| Project Type | Operating System Lab Project |
| Course Title | Operating System Lab |
| Course Code | CSE-322 |
| Programming Language | C++17 |
| GUI Framework | Qt 6 |
| Operating System | Linux / Ubuntu |
| Build System | CMake |
| University | Metropolitan University |
| Department | Computer Science and Engineering |

---
## 🎯 Project Objectives

- Monitor CPU utilization and system performance.
- Track RAM and disk utilization.
- Display running processes and their information.
- Provide process search and refresh functionality.
- Support process-control operations.
- Monitor system load averages.
- Detect potential resource bottlenecks.
- Store resource usage history in CSV format.
- Generate performance summary reports.
- Compare resource snapshots over time.

---

## ✨ Project Features

### 1. CPU Monitoring
- Monitor CPU utilization.
- Display CPU usage through indicators and charts.
- Observe CPU activity over time.

### 2. Memory Monitoring
- Monitor RAM utilization.
- Display used and available memory information.
- Show process memory information where available.

### 3. Disk Monitoring
- Monitor disk utilization.
- Display disk usage information through the dashboard.

### 4. Process Monitoring
- Display running system processes.
- Show Process ID (PID), process name, state, and RAM usage.
- Detect and count zombie processes.
- Search processes by PID or process name.
- Refresh the process list.

### 5. Process Control

ResourceWatch provides process-control operations using Linux process signals.

- *Kill:* Terminate a selected process.
- *Stop:* Temporarily stop a process.
- *Continue:* Resume a stopped process.

These operations depend on operating-system permissions and the target process state.

### 6. System Load Monitoring
- Monitor system load averages.
- Display 1-minute, 5-minute, and 15-minute load averages.
- Read load information from /proc/loadavg.

### 7. Bottleneck Detection
- Detect sustained high resource utilization.
- Use configurable resource thresholds.
- Apply consecutive-sample rules.
- Display warnings when configured conditions are met.

Default thresholds shown in the application:

| Resource | Threshold |
|---|---:|
| CPU | 80% |
| RAM | 85% |
| Disk | 90% |

A warning appears after 3 consecutive high-usage samples.

### 8. Resource History Logging
- Record resource usage samples.
- Store monitoring history in CSV format.
- Maintain historical resource data.

*Storage location:* data/resource_history.csv

### 9. Performance Report Generation
- Generate text-based performance summaries.
- Calculate average resource utilization.
- Calculate peak resource utilization.
- Display total recorded samples.

*Report location:* reports/performance_report.txt

### 10. Snapshot Comparison
- Capture current resource usage.
- Compare two resource snapshots.
- Display CPU, RAM, and disk changes.
- Identify the most changed resource.

---

## 🖥️ Project Preview

The following screenshots demonstrate the actual ResourceWatch application interface and its major functionalities.

### 1. System Dashboard

Displays real-time CPU, RAM, and disk utilization with graphical resource history charts.

![ResourceWatch System Dashboard](screenshots/dashboard.jpg)

### 2. Process Manager

Displays running processes with PID, process name, state, and RAM usage. Supports process search, refresh, Kill, Stop, and Continue operations.

![ResourceWatch Process Manager](screenshots/process-manager.jpg)

### 3. System Resources

Shows CPU, RAM, and disk utilization along with system load averages for 1, 5, and 15 minutes.

![ResourceWatch System Resources](screenshots/system-resources.jpg)

### 4. Bottleneck Detection

Monitors CPU, RAM, and disk usage against configured thresholds and displays warnings after consecutive high-usage samples.

![ResourceWatch Bottleneck Detection](screenshots/bottleneck-detection.jpg)

### 5. Performance Reports

Records resource history in CSV format and generates performance reports containing average and peak resource utilization.

![ResourceWatch Performance Reports](screenshots/performance-reports.jpg)

### 6. Snapshot Comparison

Captures and compares system resource snapshots to identify changes in CPU, RAM, and disk utilization.

![ResourceWatch Snapshot Comparison](screenshots/snapshot-comparison.jpg)

---

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C++17 | Core programming language |
| Qt 6 Widgets | Graphical user interface |
| Qt 6 Charts | Resource visualization and charts |
| CMake | Build system |
| GCC / G++ | C++ compiler |
| Linux /proc | System and process information |
| Linux Signals | Process control |
| CSV | Resource history storage |

*Target Platform:* Linux (Ubuntu)

---

## 🏗️ System Architecture

ResourceWatch follows a modular architecture consisting of monitoring, analysis, logging, and graphical interface components.

| Module | Responsibility |
|---|---|
| Qt 6 GUI | Dashboard, charts, process table, controls, settings, reports, and snapshots |
| CPU Monitor | Collect CPU utilization information |
| Memory Monitor | Collect memory utilization information |
| Disk Monitor | Collect disk utilization information |
| Process Monitor | Read process information from /proc |
| Load Monitor | Read system load averages |
| Bottleneck Detector | Analyze resource samples against configured thresholds |
| Logger and Report Generator | Store CSV history and generate performance reports |
| Snapshot Comparison | Compare CPU, RAM, and disk measurements |
| Process Control | Send supported signals to selected processes |

### Data Flow

text
Linux Kernel / System Interfaces
              |
              v
      Monitoring Modules
              |
              v
   Analysis and Logging Modules
              |
              v
            Qt GUI
              |
       +------+------+
       |             |
       v             v
   CSV History   Performance
                   Report


---
## 📂 Project Structure

The following shows the main project directories and generated output files.

```text
ResourceWatch/
│
├── gui/
│   └── CMakeLists.txt
│
├── data/
│   └── resource_history.csv
│
├── reports/
│   └── performance_report.txt
│
├── screenshots/
│   ├── dashboard.jpg
│   ├── process-manager.jpg
│   ├── system-resources.jpg
│   ├── bottleneck-detection.jpg
│   ├── performance-reports.jpg
│   └── snapshot-comparison.jpg
│
└── README.md
```

---

## ⚙️ Installation

### Prerequisites

Before building ResourceWatch, make sure your Linux system has:

- Ubuntu or another compatible Linux distribution.
- GCC / G++ compiler.
- CMake.
- Qt 6 development files.
- Qt 6 Charts development files.

### Step 1: Update System Packages

```bash
sudo apt update
```

### Step 2: Install Build Tools

```bash
sudo apt install build-essential cmake
```

Install the Qt 6 base and Qt 6 Charts development packages compatible with your Ubuntu version.

### Step 3: Clone the Repository

```bash
git clone https://github.com/shormi1mu/Operating-System-Lab-Project-.git
```
### Step 4: Navigate to the Project Directory

```bash
cd Operating-System-Lab-Project-
```

---

## ▶️ Build and Run

Navigate to the GUI directory:

```bash
cd gui
```

### Build the Project

```bash
cmake -S . -B build
```

```bash
cmake --build build -j$(nproc)
```

### Run the Application

```bash
./build/ResourceWatchGUI
```

**Note:** The executable name and build output path should match the final CMake configuration.

---
## 📚 Operating System Concepts

This project demonstrates several important Operating System concepts.

**1. Process Management**

Process enumeration, process states, process identifiers, zombie-process detection, and process-control signals.

**2. Memory Management**

Monitoring system memory utilization and displaying process memory information.

**3. CPU and System Utilization**

Sampling CPU activity and observing system resource consumption over time.

**4. File Systems and Kernel Interfaces**

Using Linux `/proc` to access system information and CSV files to store resource history.
**5. Signals and Process Control**

Using Linux process signals to stop, continue, and terminate selected processes.

**6. System Load and Resource Contention**

Monitoring load averages and identifying sustained high resource usage through threshold-based bottleneck detection.

---

## 🧪 Testing and Results

The project report documents 12 functional test scenarios covering the application's main features.

| Test ID | Test Area |
|---|---|
| TC-01 | CPU Monitoring |
| TC-02 | RAM Monitoring |
| TC-03 | Disk Monitoring |
| TC-04 | Process Monitoring |
| TC-05 | Process Search |
| TC-06 | Process Refresh |
| TC-07 | Stop and Continue Process |
| TC-08 | Zombie Process Detection |
| TC-09 | Bottleneck Detection |
| TC-10 | CSV Resource Logging |
| TC-11 | Performance Report Generation |
| TC-12 | Snapshot Comparison |

**Testing Note:** These test cases represent the documented test plan. Actual execution results and supporting screenshots or logs should be added before claiming that all tests have passed.

---
## 👥 Team Members and Contributions

This project was collaboratively developed by three students from the Department of Computer Science and Engineering, Metropolitan University.

| Team Member | Student ID | Contribution |
|---|---|---|
| Nahida Islam Shormi | 242-115-287 | Backend Implementation (System Monitoring) |
| Taiba Chowdhury | 242-115-280 | Backend Implementation (Process Monitoring) |
| MD. Nahidul Islam | 242-115-279 | Frontend/GUI Development and Analysis Report Generation |

---
## ⚠️ Limitations

- The application is Linux-specific because it relies on Linux `/proc` and process signals.
- Periodic resource sampling may not capture very short-lived resource spikes.
- Bottleneck detection uses thresholds rather than advanced prediction.
- Process-control operations depend on user permissions and process states.
- Performance reports provide basic summary statistics rather than advanced analytics.

---
## 🚀 Future Improvements

- Add more detailed historical charts and filtering options.
- Improve error handling for missing or inaccessible system data.
- Introduce automated tests for boundary conditions and invalid inputs.
- Provide configurable alerts and more detailed bottleneck explanations.
- Explore support for additional operating systems through platform-specific monitoring modules.

---
## 📖 References

1. Linux man-pages – [proc(5): Process Information Pseudo-filesystem](https://man7.org/linux/man-pages/man5/proc.5.html)
2. Linux man-pages – [kill(2): Send a Signal to a Process](https://man7.org/linux/man-pages/man2/kill.2.html)
3. [Qt Documentation](https://doc.qt.io/)
4. [CMake Documentation](https://cmake.org/documentation/)
5. [ISO C++](https://isocpp.org/)

---
## 🔗 Project Repository

**GitHub:** https://github.com/shormi1mu/Operating-System-Lab-Project-
**Demo Video:** https://youtu.be/QB5kOwDR75w?si=gHz3jBhAQSqZ8VXI

---

<p align="center">
  <b>ResourceWatch</b><br>
  Understanding and Monitoring Linux System Resources.<br><br>
  Developed as an Operating System Lab Project<br>
  Department of Computer Science and Engineering<br>
  Metropolitan University
</p>
