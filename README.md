# 🎰 qt-slot-simulator

[![CI](https://github.com/YOUR_USERNAME/qt-slot-simulator/actions/workflows/ci.yml/badge.svg)](https://github.com/AntonKli/qt-slot-simulator/actions/workflows/ci.yml)

A modular C++20 slot machine simulation built with a clean architecture approach and a Qt 6 GUI.

This project demonstrates deterministic game logic, strict separation of concerns, and professional CMake-based build configuration.

---

## 🖼 Application Preview

### Startup

![Startup](docs/screenshots/start.PNG)

### Gameplay

![Gameplay](docs/screenshots/gameplay.PNG)

### Winning Spin (3-of-a-kind highlight)

![Win](docs/screenshots/win.PNG)

---

## 🧱 Architecture

```text
core/      → Pure C++20 game logic (no Qt dependency)
app-qt/    → Qt 6 GUI layer
tests/     → Catch2 unit tests
```

The `core` module is fully testable and completely UI-independent.

The GUI acts strictly as a presentation layer.

---

## 🧠 Core Highlights

- Deterministic RNG (`std::mt19937`, seed-based)
- Configurable Paytable (Dependency Injection)
- Optional 2-of-a-kind rule
- RTP (Return-to-Player) tracking
- Monte Carlo RTP validation
- Weighted reel support
- Complete spin statistics tracking
- Exception-safe input validation

All business logic is covered by unit tests.

---

## 🖥 GUI Features

- Animated reel spin
- Progressive reel stop timing
- Win highlighting (2-kind / 3-kind)
- Toggleable rule set
- Real-time statistics
- Spin log output
- Clean Qt Widgets layout

---

## 🧪 Testing

Framework: **Catch2 v3**

Test coverage includes:

- Deterministic behavior
- Paytable injection
- Insufficient funds handling
- RTP Monte Carlo sanity check
- Weighted reel probability validation

Run tests:

```bash
ctest --test-dir build --output-on-failure
```

---

## 🛠 Tech Stack

- C++20
- Qt 6 (Widgets)
- CMake
- Ninja
- Catch2
- MSVC
- GitHub Actions (CI)

---

## 📦 Build (Windows)

```bash
cmake -S . -B build -G Ninja ^
  -DCMAKE_PREFIX_PATH="C:\Qt\6.x.x\msvc2022_64" ^
  -DCMAKE_BUILD_TYPE=Debug

cmake --build build
```

Deploy:

```bash
cmake --build build --target deploy
```

---

## 🎯 What This Project Demonstrates

- Clean separation between logic and UI
- Deterministic simulation design
- Dependency injection in C++
- Professional CMake structure
- Test-driven core development
- Understanding of probability & RTP mechanics

---


