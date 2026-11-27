# Arduino LED Blinking System — QA Documentation

**Author:** Krishna Patil | PRN: 202301070203  
**Course:** Project Management (2307476T) | B.Tech E&TC Sem VII | 2026–2027

---

## Hardware Used
- Arduino Uno
- LED
- 220 Ω resistor
- Breadboard and jumper wires

## Software Used
- Arduino IDE
- Arduino C/C++
- GitHub

## Hardware Connection
- LED anode → Digital Pin 13 → 220 Ω resistor → LED cathode → GND

## Working Principle
The Arduino Uno switches an LED ON for 1 second and OFF for 1 second, repeatedly,
using `digitalWrite()` and `delay()` calls in the `loop()` function.

## Repository Structure
```
arduino-led-blinking-qa/
├── src/
│   └── led_blink.ino
└── README.md
```

## Branches
| Branch | Purpose |
|--------|---------|
| `main` | Default, production-ready |
| `fix/led-pin` | Fix incorrect LED pin |
| `fix/gpio-initialization` | Fix missing pinMode() |
| `fix/led-timing` | Fix incorrect delay interval |
| `docs/improve-readme` | Improve README documentation |

## GitHub Issues Summary
| Issue | Title | Severity | Status |
|-------|-------|----------|--------|
| #1 | Incorrect LED pin configuration | High | ✅ Closed |
| #2 | LED does not blink | High | ✅ Closed |
| #3 | LED blinking interval is incorrect | Medium | ✅ Closed |
| #4 | Improve README documentation | Low | ✅ Closed |
