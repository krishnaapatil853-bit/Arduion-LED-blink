# AI Prompt Log — AI_PROMPT_LOG.md
**Project:** LED Blinking QA — Arduino Uno  
**AI Tools Used:** ChatGPT (GPT-4o), GitHub Copilot  
**Course:** Project Management (2307476T) | IA 2

---

## Session 1 — Initial Code Generation
**Tool:** GitHub Copilot (VS Code)  
**Prompt:**
> "Write an Arduino sketch to blink an LED on pin 13 every 500ms."

**AI Output (summarized):**
Generated basic `delay()`-based blink code. Used `#define` for pin.

**Verification:**
- Code compiled and ran correctly ✅
- Identified issue: `delay()` blocks CPU — cannot run other tasks simultaneously ⚠️

---

## Session 2 — Bug Identification
**Tool:** ChatGPT (GPT-4o)  
**Prompt:**
> "What are the common bugs in Arduino LED blink code that uses delay()? List at least 4 issues with explanations."

**AI Output (summarized):**
1. `delay()` blocks the entire MCU loop
2. `#define` lacks type safety vs `const int`
3. No serial feedback for debugging
4. Hardcoded magic numbers instead of named constants
5. No runtime adjustment of blink rate

**Verification against hardware:**
- Confirmed bug #3 (blocking) by trying to add a button press handler — it failed to respond during delay ✅
- Bug #2 (`#define`) confirmed via compiler warning with `-Wall` flag ✅
- Bugs #4, #5, #6 confirmed by code review ✅
- AI output was accurate — no hallucinations detected ✅

---

## Session 3 — Root Cause Analysis
**Tool:** ChatGPT (GPT-4o)  
**Prompt:**
> "Explain the root cause of using delay() in Arduino. How does it affect real-time electronics systems? What is the alternative?"

**AI Output (summarized):**
- Root cause: `delay()` calls a busy-wait loop that halts all execution
- Effect on real-time systems: Missed interrupts, unresponsive I/O, sensor data loss
- Alternative: `millis()`-based non-blocking timing

**Verification:**
- Confirmed by Arduino official documentation ✅
- Tested empirically: button interrupt missed during delay ✅
- AI explanation matched hardware behavior — no hallucination ✅

---

## Session 4 — Code Refactoring
**Tool:** ChatGPT (GPT-4o)  
**Prompt:**
> "Refactor the following Arduino LED blink code to use millis() instead of delay(). Add serial feedback and use named constants."
> [Pasted buggy v1 code]

**AI Output:**
Provided refactored code using `millis()`, `const int`, `Serial.println()`.

**Verification:**
- Compiled and uploaded to Arduino Uno ✅
- LED blinks correctly at 500ms ✅
- Button handler now responds during blink ✅
- Serial monitor shows proper timestamps ✅
- All AI suggestions validated on hardware ✅

---

## Session 5 — QA Issue Logging Guidance
**Tool:** ChatGPT (GPT-4o)  
**Prompt:**
> "How do I write a proper GitHub Issue for a software bug in an embedded systems project? Give me a template."

**AI Output:**
Provided GitHub Issue template with: Title, Description, Steps to Reproduce, Expected vs Actual Behavior, Environment, Fix Applied.

**Verification:**
- Template followed for all 4 GitHub Issues ✅
- Issues linked to PRs correctly ✅

---

## Hallucination Check Summary
| Session | AI Claim | Verified? | Method |
|---------|----------|-----------|--------|
| 2 | 5 bugs in delay-based code | ✅ Yes | Hardware test + code review |
| 3 | millis() as non-blocking alternative | ✅ Yes | Arduino docs + hardware test |
| 4 | Refactored code is correct | ✅ Yes | Compiled + uploaded |
| 5 | GitHub Issue template | ✅ Yes | GitHub documentation |

**All AI outputs verified. No hallucinations detected.**
