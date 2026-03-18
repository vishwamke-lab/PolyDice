# PolyDice

**Static header-only polyhedral dice library for Arduino**

*C++11 • Zero heap • Template array safety • RPG-ready*

## 🚀 Features

- 🎲 **Polyhedral dice**: d4, d6, d8, d10, d12, d20, d100
- ⚡ **Static methods**: `PolyDice::roll(20)` — no instances needed
- 🌱 **Lazy auto-seeding**: First roll seeds automatically
- 💾 **Zero Heap**: Stack-only, no allocations
- 🛡️ **Template safety**: `rollMultiple()` **compile-time** array bounds checking
- 🔌 **Universal**: AVR (Uno), ESP32, SAMD, Teensy

## 📦 Installation

### Arduino IDE

```
Sketch → Include Library → Add .ZIP Library → PolyDice.zip
```

### PlatformIO

```ini
lib_deps =
    vishwavardhan/PolyDice
```

## 💻 Quick Start

```cpp
#include <PolyDice.h>

void setup() {
  Serial.begin(115200);
  // NO setup needed - auto-seeds on first roll!
}

void loop() {
  Serial.println(PolyDice::roll(20));           // d20
  Serial.println(PolyDice::rollSum(6, 4));      // 4d6 sum
  delay(1000);
}
```

## 📚 API Reference

| Function | Description | Safe? |
|---|---|---|
| `roll(sides)` | Single die | ✅ Always |
| `rollSum(sides, count)` | Sum NdM | ✅ Always |
| `rollMultiple(sides, count, array)` | Template array ref | 🛡️ Compile-time bounds |

## 🎯 Template Safety Example

```cpp
uint8_t dice[8];
PolyDice::rollMultiple(6, 4, dice);     // ✅ Compiles (4 ≤ 8)

uint8_t tiny[1];
// PolyDice::rollMultiple(6, 4, tiny);  // ❌ COMPILE ERROR!

if (PolyDice::rollMultiple(6, 9, dice)) {  // Runtime false (9 > 8)
  // Safe to use dice[0..8]
}
```

## 🔧 Entropy (No Pins!)

```
randomSeed(&ensureSeeded ^ millis() ^ micros())
```

Function pointer + timing jitter = unique seed every boot

## ✅ Compatibility

| Platform | Templates | Status |
|---|---|---|
| Arduino Uno | ✅ Full | Tested |
| ESP32 | ✅ Full | Full |
| Teensy | ✅ Full | Full |

## 📁 Structure

```
PolyDice/
├── library.properties
├── library.json
├── keywords.txt
├── PolyDice.h       ← Single header
├── README.md
└── examples/
    └── PolyDiceTest/PolyDiceTest.ino
```

## 📄 License

MIT © 2026 Vishwavardhan

Production-ready embedded dice with compile-time array safety!