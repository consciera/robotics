# Session 06: head yaw (slot 30) idle thermal check

Read-only. No `LowCmd_`, no `ReleaseMode`, no motion-switcher calls. The robot
lay flat throughout and no alarm appeared. Times are from the robot's clock.

## Before

- **Earlier the same day:** the head sat turned right and wouldn't re-centre
  in damping.
- **After about 15 min upright:** the app reported "Motor 30 — winding
  overheating". There was no other alarm. Battery was at 72%.
- **After a 30-minute cooldown:** the warning had cleared.
- **On power-up:** the head made a sharp seek to the left before "startup
  complete".

## Log

- **06:23:** the robot answered over Wi-Fi at 3 min uptime. It rejoined Wi-Fi
  after a boot with no help, which closes the session 05 open item. The
  Ethernet cable address didn't answer; the cable wasn't needed.
- **06:24:** built `src/thermal_log.cpp` on the Jetson. A 2 s test worked.
  - Posture: pitch −64.3°, roll −10.1°. That's lying back, propped about 12°
    higher than session 05's −76° and tilted to one side.
- **06:24:36:** capture started. One sample every 2 s for 600 s, 301 samples,
  covering all 26 live slots.
  - File: `data/head_yaw_idle_10min.csv`.
  - Columns: `t, slot, q, dq, tau, temp0, temp1, mode, motorstate, vol`. The
    last two go beyond the brief.
- **06:34:36:** capture finished.

## Results

### 1. Slot 30 `q` at rest: −6.64°, a new value

- It's not the ~110–115° of sessions 01 and 02, and not the exact 0.00 of
  session 05.
- It read **exactly −6.64° in all 301 samples**, with zero spread. Every other
  slot shows normal ±0.01° jitter; slot 29 read −34.49 to −34.50.
- The frozen reading is the same pattern as session 05's exact 0.00. Slot 30's
  position value looks held or latched rather than measured live.

### 2. Slot 30 `tau` while uncommanded: about 0.002 N·m

- Range 0.000 to 0.003 N·m, mean 0.0022.
- That's not exactly 0.00, but it's **the smallest of all 26 slots**.
- For comparison:
  - slot 29: mean −0.029;
  - slot 26: mean −0.030;
  - the busiest leg slots: |tau| around 0.06.
- So there's no sign of slot 30 pushing against a phantom error. One caveat:
  `tau_est` is an estimate, and it may not track the winding current exactly.

### 3. Temperature trend (temp0)

| | start | end | change |
|---|---|---|---|
| **Slot 30 (head yaw)** | **34** | **36** | **+2** |
| Slot 29 (head pitch) | 28 | 30 | +2 |
| Slot 26 (right wrist) | 28 | 28 | 0 (range 27–29) |
| Median of 26 slots | 28 | 29 | +1 |

- Everything warmed slightly. Several slots rose 2 to 3 °C, the most being
  slots 13 and 17 at +3.
- **Slot 30 rose no faster than its neighbour, slot 29.**
- **Slot 30 is still the hottest motor:** about 6 to 7 °C above the median from
  the first sample to the last. Session 05 also had it warmest, at 37 °C.

### 4. `temperature()` has two elements

- The SDK defines `temperature()` as a 2-element array (`std::array<int16_t, 2>`).
- The two readings differ on every slot.
- On slot 30:
  - temp1 stayed at a flat 33 °C;
  - temp0 rose from 34 to 36 °C;
  - so the gap widened from 1 to 3 °C.
- On slot 29, both readings rose together.
- Which reading is the winding and which is the housing or driver isn't
  documented. That's a guess, not a known.

`mode` read 1 and `motorstate` read 0 on every slot, every sample. No error
bits were set.

## Verdict

**The brief's test does not confirm the fault.** Slot 30 did not rise while
the others stayed flat. It warmed at the same rate as head pitch, and its
torque was close to zero.

What the run does show:

- **Slot 30 runs hot with almost no torque.** It sits 6 to 7 °C above the
  median at idle, and that offset holds across sessions.
- **The position reading is frozen.** It holds an exact value with zero
  spread, as in session 05.

Together these point more at the encoder or the zero reference than at a motor
fighting an error. But this run can't separate the two.

**Not tested, and outside this brief:** the overheat happened while the robot
was upright, under damping, after 15 minutes. Lying flat and idle doesn't
reproduce those conditions. Testing upright would need a separate,
operator-approved brief.

## Follow-up: is the position sensor dead?

The test: read slot 30 again after the head is moved by hand. If it still
reads −6.64°, the sensor isn't tracking.

| Time | State | Slot 30 `q` | `tau` | temp0 / temp1 | `vol` |
|---|---|---|---|---|---|
| 06:37:46 | not moved since boot | −6.64 (3 of 3 samples) | 0.002 to 0.003 | 37 / 33 | 24.00 |
| 06:39:34 | after the operator turned the head by hand | **−89.30** (3 of 3 samples) | 0.002 | 37 / 33 | 24.00 |

**The sensor is not dead.**

- The reading followed the hand turn, by about 83°.
- One sample caught some motion: `dq` −0.66 deg/s.
- The zero-spread "frozen" value is just what this joint reports when it
  isn't moving. Its readings don't jitter at rest, unlike the other 25 motors.
  Session 05's exact 0.00 was probably the same thing.
- The head stayed where it was put, and torque didn't change when it was
  turned. So the motor wasn't resisting.

**What still stands out:**

- **`vol` is fixed at 24.00 V** on slot 30. All 25 other motors read the bus
  at 36.5 to 37.0 V, moving with the battery. This is either a different motor
  or supply on the head, or a value that's never updated. Not known which.
- **temp1 is fixed at 33 °C,** while temp0 keeps climbing at idle: 34, then 36,
  then 37 °C over about 15 minutes. Slot 30 stays the hottest motor with near-zero torque.

**Open question:** is the ~6 to 7 °C excess heat real winding heat, or a temp0
reading that's off? An independent check, such as a touch or IR thermometer on
the yaw motor housing compared with the head-pitch motor, would settle it
without sending any command.

## Follow-up: hand check by the operator, robot powered off

- **No grinding, clicking or gritty spot.** A gear slip from the session 02 and
  05 hand turns now looks unlikely.
- **The head turns smoothly to one side by itself, ending in a "slick snap".**
  It can be brought back to centre gently by hand.
- Unknown: is that pull from gravity (the robot was lying propped and tilted,
  roll about −10°), or from something inside, such as cable tension or a
  detent? Next check: repeat with the torso upright and supported, still
  powered off.

## Correction (next boot)

- **temp1 on slot 30 is not fixed.** It read 33 °C at a fresh boot, then
  35 °C once the robot was in stand-lock mode lying flat.
  - In session 06 it never moved off 33, and that is all this log showed.
  - It does update. The earlier "fixed" was this log's reading, not a fault.
- **In stand-lock mode, lying flat:**
  - slot 30 tau was 0.097 N·m, about 50 times its 0.002 N·m in damping;
  - head pitch (slot 29) held 1.36 N·m against gravity.

## Head-centre offset: comes and goes between boots

- **Boot A:** the head was centred by hand in damping, then turned away again
  when switched to stand-lock.
  - Slot 30 read −0.55° in lock. So the motor's zero was not the visual centre.
- **Boot B:** the operator restarted without touching the head. It came up
  looking correct.
  - Upright: pitch 0.8°, roll 1.2°.
  - Slot 30: q 0.11°, tau −0.015, temp 37/37 °C at 1 min uptime, vol 24.00.
  - Slot 29: q 0.53°, tau −0.485, temp 26/25 °C.
  - Here the motor's zero and the visual centre agree.
- **Hypothesis (unproven):** the yaw joint sets its reference at power-on. The
  sharp seek at "startup complete" would be that homing. If the head is off
  centre at boot, from hand-turning or swinging by gravity while lying tilted,
  that boot's zero is off by the same amount.
  - **Test:** boot once with the head centred by hand, and once with it turned
    about 30° to one side. Compare where stand-lock puts it.
- Slot 30 is still the hottest motor, at 37 °C one minute after boot, against
  about 25 °C for the others.
