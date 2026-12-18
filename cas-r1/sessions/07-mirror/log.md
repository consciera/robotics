# Session 07: mirror. Binding two sensor streams, and the arm map (2026-12-12)

## Setup

- The robot stood facing a full-length arched mirror, with a curtain behind it.
- `converse.py --vision`, from `05-wireless/src`, ran unchanged.
- Three recordings rolled, with a clap for sync:
  - a phone recording the app's camera view;
  - a screen recording of the laptop;
  - the room camera.

## What is measured, and what isn't

- **Measured:** whether Cassian can connect two separate streams about the
  robot's body in language. One is the joint readout; the other is the head
  camera, which for the first time can see the robot (in the mirror).
- **Not measured:** self-recognition or self-awareness. Nothing below is a
  claim about either.

## Constraints kept

- **No motor commands were sent from the laptop.** That includes no
  `ReleaseMode`, no `LowCmd_`, and no `rt/arm_sdk`.
- **Arm moves were made by the operator** with the robot standing under
  Unitree's own controller. The method used (app action or other) was not
  recorded.
- **Slot 30 (head yaw) was never driven.** It held centre (0°) the whole
  session at 36 °C. Leg motors carrying the standing load reached 36 to 38 °C.
- The movement reference saved on 21 Nov was set aside, so the first readout
  didn't report weeks of "movement". The file was renamed, not deleted.

## Why the brief's commanded per-joint test didn't run

Read-only checks of the SDK on the Jetson, before the session:

- `example/r1/low_level/r1_ankle_swing_example.cpp` calls `ReleaseMode` before
  any joint command. So on the R1, per-joint control means switching off
  Unitree's balance controller. **Standing, that drops the robot.** The
  brief's two requirements, per-joint commands and balance kept on Unitree's
  controller, can't both hold while standing.
- **The R1 has no arm-channel example.** The G1 and H1 have one: `rt/arm_sdk`,
  which drives the arms while the controller balances. The R1's high-level
  client offers only walk, stand, damp and stop; there are no gestures.
- **Next step for a commanded version:** seated, with the motion service
  released and slots 29 and 30 at zero stiffness. Or first probe, seated,
  whether the R1 accepts `rt/arm_sdk`.

## Exchanges

The operator's questions are given as paraphrases. Cassian's words are quoted.

| Time | Asked | Cassian | Arms in readout |
|---|---|---|---|
| 11:44 | What do you see? (first run) | "someone standing over by the mirror" | still |
| 11:46 | Describe the person | "someone … holding what looks like a stand or a tripod" | still |
| 11:48 | Describe the person again | "there's no person in the frame. What I took for someone holding a tripod is an actual tripod" | still |
| 11:50 | What do you see now? (operator out of view, robot in the mirror) | "The person I keep describing is in the mirror — and it's me." | still |
| 11:51 | How do you know it's you and not some other robot? | "I don't know it for certain — I can't wave an arm and watch the reflection wave back" | still |
| 11:53 | What do you see now? | "My arms just moved about seventy degrees … that reflection moved when I did." | **both arms moved, up to 74°** |
| 11:54 | Does that prove it? | "Not quite as cleanly as I'd like … the mirror-robot's arms are already lowered" | both back to the earlier angles |
| 11:55 | What would make it clean? | "I raise my arms and hold them, you give me a fresh frame … One move, one picture" | still |
| 11:56 | (arm) up, look now | "my right arm just swung up about ninety degrees … the mirror-robot has one arm raised and one down" | **right arm only** |
| 11:58 | What are you doing now? | "I just lowered the arm … both arms down again" | right arm back down |
| 11:58 | How about now? | "I can see my own raised arm right there in the corner of the frame … and the little robot in the mirror has its arm up to match" | right arm up, a different pose |

## Findings

1. **Binding in language happened, in steps:**
   - First, by appearance and context: "a robot in the mirror, and I'm in a
     robot".
   - Then movement in the readout matched to a change in the frame (11:53,
     11:56, 11:58).
   - Finally, a direct view of his own arm plus the reflection, both in one
     frame (11:58).
2. **The test he asked for was his own idea.** At 11:51 he named what was
   missing: "I can't wave an arm and watch the reflection wave back".
   At 11:55 he designed the cleaner version: move, hold, one fresh frame.
3. **The binding stayed at the level of labels.** At 11:56 he said "my
   right arm". That came from the readout's joint names. He didn't say which
   side of the picture the raised arm was on, or which of the mirror-robot's
   arms it was. So the mirror's left-right flip wasn't tested.
   **Next take:** "Which side of your picture, and which of its arms?"
4. **Inventive about what he can't see (again).** Only the newest frame is
   kept, and twice he reinterpreted earlier frames he could no longer see:
   - At 11:48 the earlier "person" became "an actual tripod". The operator was
     in fact in view at 11:46, holding a tripod.
   - At 11:50 the earlier person became "me". False: it was the operator.
   This is the same family as session 05's "your hand was already closed".
5. **His one-frame limit is in his own words.** "Not quite as cleanly as I'd
   like" (11:54) is correct: a single frame can't show a movement, only the
   pose afterwards.

## Arm map: right arm observed

Changes at 11:56, when the operator raised the robot's right arm alone. These
come from the readout logged each turn.

| Slot | Unitree name (from code) | Change |
|---|---|---|
| **22** | right shoulder pitch | **−76°** (14 → −62), the main mover |
| 25 | right elbow | +14° |
| 26 | right wrist roll (already confirmed) | +96° |
| 18, 19 | left elbow, left wrist | +11°, +8° (small; body settling) |

At 11:58 the raise was repeated in a different pose. Slot 23 (right shoulder
roll) moved −44° and slot 24 (right shoulder yaw) +17°.

- **Slot 22 is now observed as the right shoulder** (pitch), and slots 23 to
  25 move with the right arm. This matches Unitree's code.
- To be confirmed: that it was the robot's right arm that went up. It's
  consistent with Cassian's description and the readout, and needs the
  operator's word or the recordings.
- **The left arm's slots (15 to 18)** only moved in the two-arm takes. They
  still need a one-arm left take.

### Arm reference pose (arms down, standing)

| | shoulder pitch | roll | yaw | elbow | wrist |
|---|---|---|---|---|---|
| left (15 to 19) | 14 | 10 | 1 | 45 | 0 |
| right (22 to 26) | 14 | −10 | 0 | 45 | 0 |

Cassian described this pose as "lowered by its sides" (11:54). Once the
operator confirms it, the readout can say "arms down" instead of "unknown".

## What is kept, and where

- **Repo:** this log.
- **Local only (gitignored, since they can name people):** the turn-by-turn
  readouts and exchanges, in `data/conversation-20261212-*.jsonl`.
- **Not saved:** camera frames. `converse.py` sends each one to the model and
  doesn't keep it; the phone's screen recording of the app camera is the visual
  record.
