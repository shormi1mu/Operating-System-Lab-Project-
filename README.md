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
