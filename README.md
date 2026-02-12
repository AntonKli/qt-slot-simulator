# 🎰 Qt Slot Simulator

A modern **C++20 slot machine simulator** with Qt GUI, deterministic RNG, unit tests and RTP tracking.

This project demonstrates clean architecture, separation of concerns, reproducible randomness and test-driven core logic.

---

## ✨ Features

### 🎮 Gameplay
- 3-Reel slot machine
- Adjustable bet
- Balance tracking
- Symbol-based paytable
- Deterministic RNG (seed-based)
- Detailed spin log

### 📊 Statistics (Core-driven)
- Total Spins
- Total Wins
- Total Bet
- Total Payout
- RTP (Return To Player)

### 🧪 Testing
- Catch2 (v3)
- CTest integration
- Deterministic tests
- Monte Carlo RTP sanity test

---

## 🏗 Architecture

The project is separated into:

```
core/      → Pure game logic (no Qt dependency)
app-qt/    → GUI layer
tests/     → Unit tests (Catch2)
```

### Core Principles

- Core is a static library
- No UI dependencies in game logic
- Reproducible RNG via `std::mt19937`
- Paytable abstraction
- Explicit stats tracking inside `Game`
- Modern C++20 features (`span`, `[[nodiscard]]`, etc.)

---

## 🖼 Application Preview

Create this folder structure in your repo:

```
docs/screenshots/
```

Then add your screenshots and reference them like this:

### Startup

![Startup](docs/screenshots/start.png)

### Gameplay

![Gameplay](docs/screenshots/gameplay.png)

### Winning Spin

![Win](docs/screenshots/win.png)

---

## 🎯 Paytable (Default)

| Symbol | Multiplier |
|--------|------------|
| Cherry | x2 |
| Lemon  | x3 |
| Bell   | x5 |
| Seven  | x10 |

Payout formula:

```
payout = bet * multiplier
```

Only triple matches pay.

---

## 📊 RTP Calculation

RTP is calculated as:

```
RTP = total_payout / total_bet
```

The RTP is dynamically updated and verified via Monte Carlo test.

---

## 🧪 Running Tests

From project root:

```bash
cmake --build build
ctest --test-dir build --output-on-failure
```

All tests should pass.

---

## 🖥 Build Instructions (Windows + MSVC + Qt)

### Configure

```bash
cmake -S . -B build -G Ninja ^
  -DCMAKE_PREFIX_PATH="C:\Qt\6.10.2\msvc2022_64" ^
  -DCMAKE_BUILD_TYPE=Debug
```

### Build

```bash
cmake --build build
```

### Run

```bash
.\build\app-qt\qt-slot-simulator.exe
```

If launching manually, ensure Qt DLLs are available  
(e.g. run from a configured MSVC environment or use Qt Creator).

---

## 🧠 Technical Highlights

- Modern C++20
- Clean modular CMake setup
- FetchContent for Catch2
- Deterministic game logic
- Exception-safe validation
- Encapsulated paytable logic
- Explicit stats model
- Test-driven development

---

## 🚀 Roadmap

Planned improvements:

- Weighted reels
- Multiple paylines
- Bonus symbols
- Configurable paytable via JSON
- Persistent stats
- CI pipeline (GitHub Actions)
- Packaging via CPack
- Cross-platform build (Linux/macOS)

---

## 📌 Purpose

This project was built as a portfolio piece to demonstrate:

- Clean C++ architecture
- Separation of UI and business logic
- Testing strategy
- Build system competence
- Professional project structure

---

