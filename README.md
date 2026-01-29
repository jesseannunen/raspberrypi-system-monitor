# Raspberry Pi System Monitor

A lightweight embedded Linux system monitoring application for Raspberry Pi.

The project is designed with an embedded mindset:
- headless operation by default
- managed via systemd
- optional GUI for development and debugging

## Features
- Headless system monitoring service (systemd-managed)
- Optional GTK-based GUI
- CPU temperature monitoring
- RAM usage monitoring
- Fan status monitoring
- Persistent logging via systemd

## Technologies
- C++
- Embedded Linux (Raspberry Pi OS)
- systemd
- GTK (optional GUI)
- Linux system interfaces (`/sys`, `/proc`)

## Running modes

### Headless mode (production)
Used by systemd and intended for embedded operation.

bash
system_monitor --nogui

### GUI mode

Intended for development and debugging.

system_monitor

## Technologies Used

- C++

- Embedded Linux (Raspberry Pi OS)

- systemd

- GTK (optional GUI)

- Linux system interfaces (/sys, /proc)

## Installation
Build
g++ system_monitor.cpp -o system_monitor `pkg-config --cflags --libs gtk+-3.0`

## Install binary
sudo cp system_monitor /usr/local/bin/
sudo chmod +x /usr/local/bin/system_monitor

## Install systemd service
sudo cp systemd/system_monitor.service /etc/systemd/system/
sudo systemctl daemon-reload
sudo systemctl enable system_monitor
sudo systemctl start system_monitor

## Logging

When running as a systemd service, output is written to:

/var/log/system_monitor.log


Logs can be viewed using:

tail -f /var/log/system_monitor.log

## Project Structure
.
├── src/
│   └── system_monitor.cpp
├── systemd/
│   └── system_monitor.service
├── README.md
└── .gitignore

## Development Notes

This project was developed with the assistance of AI-based tooling.
All design decisions, integration work, debugging, and testing were performed by the author.

The purpose of the project is to demonstrate embedded Linux concepts
rather than to provide a production-ready monitoring solution.
