# 🎰 Qt Slot Simulator

[![CI](https://github.com/YOUR_USERNAME/qt-slot-simulator/actions/workflows/ci.yml/badge.svg)](https://github.com/YOUR_USERNAME/qt-slot-simulator/actions/workflows/ci.yml)

A modern **C++20 slot machine simulator** with Qt GUI, deterministic RNG, unit tests and RTP tracking.

This project demonstrates clean architecture, separation of concerns, reproducible randomness and test-driven core logic.

---

## 🚀 Overview

`qt-slot-simulator` is a modular C++ project consisting of:

- a **pure core library** (no Qt dependency)
- a **Qt 6 GUI application**
- a **unit test suite (Catch2)**
- a clean, modular **CMake build setup**

The focus is on architecture, testability, and reproducible simulation.

---

## 🧱 Project Structure

```text
qt-slot-simulator/
│
├── core/        # Pure game logic (static library)
├── app-qt/      # Qt 6 GUI application
├── tests/       # Unit tests (Catch2)
└── CMakeLists.txt
