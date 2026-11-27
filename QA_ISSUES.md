# QA Issues Log

## Issue #1 — Blocking `delay()` Halts MCU (CRITICAL)
**Logged by:** [Your Name]  
**AI Tool Used:** ChatGPT  
**Severity:** Critical  
**Label:** `bug`, `performance`

**Description:**  
The original code uses `delay(500)` which is a blocking call. During the 500ms wait, the entire MCU is frozen — no interrupts can be handled, no sensors can be read, no UART communication can occur.

**Steps to Reproduce:**
1. Upload `led_blink_v1_buggy.ino` to Arduino Uno
2. Add a button with interrupt on pin 2
3. Press button during LED blink — no response observed

**Expected Behavior:** Button press should trigger immediately regardless of blink state  
**Actual Behavior:** Button press ignored during 500ms delay window  
**AI Root Cause Analysis:** ChatGPT confirmed that `delay()` calls `_delay_ms()` which is a busy-wait, blocking all execution  
**Hardware Verification:** ✅ Confirmed — interrupt missed during delay  
**Fix:** Use `millis()`-based non-blocking timing (PR #1)  
**Status:** ✅ Closed — Fixed in PR #1

---

## Issue #2 — `#define` Lacks Type Safety (MEDIUM)
**Logged by:** [Your Name]  
**AI Tool Used:** GitHub Copilot  
**Severity:** Medium  
**Label:** `code-quality`

**Description:**  
`#define LED_PIN 13` is a preprocessor macro with no type. This can cause subtle bugs in expressions, operator precedence issues, and prevents IDE type-checking.

**AI Root Cause Analysis:** ChatGPT explained that `#define` performs text substitution without type, while `const int` is type-safe, occupies no extra RAM (compiler optimizes it away), and is visible in debuggers.  
**Hardware Verification:** ✅ Confirmed via `-Wall` compiler flag which raised a warning  
**Fix:** Replace with `const int LED_PIN = 13;` (PR #1)  
**Status:** ✅ Closed — Fixed in PR #1

---

## Issue #3 — No Serial Debug Feedback (MEDIUM)
**Logged by:** [Your Name]  
**AI Tool Used:** ChatGPT  
**Severity:** Medium  
**Label:** `debugging`, `enhancement`

**Description:**  
Serial port is initialized in `setup()` but never used. Without serial feedback, there is no way to verify LED state changes, timestamps, or system health remotely.

**AI Root Cause Analysis:** Serial initialized but no `Serial.print()` calls anywhere in the code. In cross-domain electronics, serial logging is essential for QA.  
**Fix:** Add `Serial.println()` with timestamps on each state change (PR #1)  
**Status:** ✅ Closed — Fixed in PR #1

---

## Issue #4 — Magic Number Hardcoded (LOW)
**Logged by:** [Your Name]  
**AI Tool Used:** ChatGPT  
**Severity:** Low  
**Label:** `code-quality`

**Description:**  
`int blinkDelay = 500;` — the value 500 is a magic number. If the blink interval needs to change, it must be traced through the code manually.

**AI Root Cause Analysis:** Magic numbers reduce readability and maintainability. ChatGPT recommended `const unsigned long BLINK_INTERVAL = 500;` for clarity.  
**Fix:** Replaced with named constant `BLINK_INTERVAL` (PR #1)  
**Status:** ✅ Closed — Fixed in PR #1

---

## Issue #5 — No Runtime Blink Rate Adjustment (LOW)
**Logged by:** [Your Name]  
**AI Tool Used:** ChatGPT  
**Severity:** Low  
**Label:** `enhancement`

**Description:**  
Blink rate is fixed at compile time. In a real electronics system, blink rate might need to change based on sensor input (e.g., faster blink = error state).

**Fix:** Parameterize blink interval via Serial command input (PR #2)  
**Status:** ✅ Closed — Fixed in PR #2

---

## Issue #6 — No Watchdog / Health Monitoring (LOW)
**Logged by:** [Your Name]  
**AI Tool Used:** ChatGPT  
**Severity:** Low  
**Label:** `reliability`

**Description:**  
No mechanism to detect if the LED stops blinking (e.g., due to a software hang). In production electronics, a watchdog timer or health log is essential.

**AI Root Cause Analysis:** ChatGPT recommended adding a secondary status LED and serial heartbeat as a software watchdog indicator.  
**Fix:** Added `STATUS_LED` on pin 12 + serial timestamp log (PR #2)  
**Status:** ✅ Closed — Fixed in PR #2
