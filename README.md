# Custom Flight Controller — PCB Design, Firmware & Telemetry

End-to-end design of a custom drone flight controller: electronic schematic and PCB layout in **KiCad**, embedded firmware (**Arduino/C++**), and monitoring/visualization tools (**Python** & **Web Dashboard**).

## Project Structure

* **`FC CUP/`** — Main KiCad project (`pcb 1.kicad_sch`, `pcb 1.kicad_pcb`, `pcb 1.kicad_pro`)
* **`simul.ino`** — Embedded firmware for data acquisition and control
* **`visual.py`** — Python script for data visualization
* **`dashboard.html`** — Lightweight web interface for monitoring / telemetry

## Tech Stack

* **Hardware / ECAD:** KiCad (schematic capture, PCB routing, footprint management)
* **Embedded:** C/C++ (Arduino)
* **Visualization & Tools:** Python, HTML/JS

## Project Status

* KiCad schematic and PCB designed and iterated
* Baseline firmware and visualization scripts functional
* Next steps: attitude filtering integration (Kalman filter), PCB fabrication, and bench testing
