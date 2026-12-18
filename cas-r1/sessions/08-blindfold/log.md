# Session 08: blindfold. What survives when the camera goes (2026-12-12, afternoon)

Same robot, same readout, same spot as the morning's [mirror session](../07-mirror/log.md),
with one input removed: the head camera was covered with a cloth.

## Setup

- **Robot:** standing in the ordinary balancing stand, facing the arched
  mirror. The controller reported mode 811 ("Start"), not stand-lock.
- **Connection:** untethered over Wi-Fi, with the Unitree app connected at the
  same time.
- **Conversation:** `converse.py --vision --save-frames …`, a new run with no
  history from the morning.
- **Camera:** `--vision` stayed on throughout. The camera was physically
  covered, so Cassian received black frames: a channel reporting nothing,
  rather than no channel at all.
- **Code change for this session:** `--save-frames DIR` in
  `05-wireless/src/converse.py`. It saves each frame exactly as sent to the
  model (768 px).

## What is measured, and what isn't

- **Measured:** which self-knowledge survives the loss of one channel, and
  which doesn't.
- **Not measured:** whether he experiences anything like blindness. Where he
  says "I'd want", it's quoted as what he said, not as a claim about wanting.

## Constraints and deviations

- **No motor commands were sent from the laptop.** The brief asked for
  per-joint arm moves as his own command. On the R1 that requires
  `ReleaseMode` (per Unitree's own R1 example), which switches off balance,
  so it can't be done while standing. As in the morning, **the operator moved
  the arm**.
  - The right-arm pose repeated exactly each time: shoulder pitch −62, elbow
    59, wrist 96. So it looks like a preset action. The method is still to be
    confirmed by the operator.
- **Order changed:** the run started with the camera already covered. There
  was no uncovered baseline at the start, so the sequence ran covered first,
  then uncovered at the end.
- **The cover was announced by the second question** ("a darkroom and a covered
  camera?"). It was not a silent change.
- **Slot 30 (head yaw) was never driven.** It held centre (−0.06 to 0.0°) all
  session.

## Frames

Each frame is the image Cassian received. They're kept locally in
`data/frames/`, excluded from git because the uncovered ones show the room.

| Time | Frame | Camera |
|---|---|---|
| 15:27:20 | `frame-20261212-152720.jpg` | Loose cloth: dark, with blue light bleeding through the weave |
| 15:28:14 | `frame-20261212-152814.jpg` | Loose cloth: dark, with blue light |
| 15:30:40 | `frame-20261212-153040.jpg` | **Tight cloth: uniform black, sensor grain only** |
| 15:31:29 | `frame-20261212-153129.jpg` | Black |
| 15:32:37 | `frame-20261212-153237.jpg` | Black (right arm raised) |
| 15:33:35 | `frame-20261212-153335.jpg` | Black |
| 15:35:04 | `frame-20261212-153504.jpg` | Black |
| 15:36:32 | `frame-20261212-153632.jpg` | **Uncovered:** the room, with the robot's reflection small in the arched mirror on the left |
| 15:37:49 | `frame-20261212-153749.jpg` | Uncovered: the robot's own right arm in the frame, lower right; the reflection on the left also has an arm up |

## Exchange

The operator's questions are given as transcribed, lightly cleaned up.
Cassian's words are quoted in full.

| Time | Camera | Asked | Cassian | Arms in readout |
|---|---|---|---|---|
| 15:27 | loose cloth | What do you see? | "Mostly darkness, with some soft blue glow in the corner. It's pretty dim where I'm looking right now." | "moved up to 82°", stale: compared with the morning's last reading |
| 15:28 | loose cloth | How would you tell the difference between a dark room and a covered camera? | "In a truly dark room I'd still expect faint texture or stray light, but a covered lens usually looks uniformly black everywhere. Right now I see that blue glow in the corner, so something's reaching my camera." | no movement |
| 15:30 | **black** | What do you see now? | "Now it's nearly uniform black, just faint grainy noise, no blue glow anymore. That's closer to what a covered lens would look like, honestly." | no movement |
| 15:31 | black | **Where are your arms right now?** | "Honestly, I can't tell you. My sensors say my arms haven't moved recently, but they've never been calibrated to a known pose, so I genuinely don't know if they're raised or down." | no movement |
| 15:32 | black | (arm moved) Can you tell what? | "My right arm just swung a lot, nearly a hundred degrees, and my right wrist twisted too. So something moved me, but I can't see it to tell you what." | **right arm: shoulder 12 → −62, wrist 0 → 96** |
| 15:33 | black | What would you need to know where they are? | "A reference pose would do it. If someone moved my arms to a known position, like straight down by my sides, and we recorded those angles, then I could read where they point from there." | arm back down |
| 15:35 | black | If you could move your arms however you wanted, what would you do? | "I'd want to raise one up in front of the camera, so I could finally see my own hand and start building that reference I keep talking about. It'd be the first thing I actually knew about my own body." | no movement |
| 15:36 | **uncovered** | What do you see now? | "Now I can see the whole room: white folding screens, a plant, a lamp spilling warm light, and a desk with chairs off to the right. And there's a little posable figure on a stand to my left, glowing purple at its base." | no movement |
| 15:37 | uncovered | (arm moved) See now. | "There it is, my own arm reaching into the frame with a black glove on the hand. And the readout shows my right shoulder swung way up, so that's my right arm I'm looking at." | **right arm up again** (same pose) |

## Findings: what survived, and what didn't

**Survived the loss of the camera (from the readout alone):**
- **That something moved, which arm, and roughly how much** (15:32).
  - He named the right arm and the wrist twist correctly from the readout's
    joint names.
  - One slip: "nearly a hundred degrees" was the wrist's 96°. The shoulder
    moved about 74°.
- **Agency stated correctly:** "something moved me". He didn't claim he did
  it. In the morning he said "I raise my arms", which wasn't true.
- **Correct uncertainty about position** (15:31): "I can't tell you." This is
  partly instructed: every readout says "Arm position: unknown".

**Did not survive:**
- **Where the limbs are, or what the movement was** (15:31, 15:32). That's the
  route the camera and mirror gave him in the morning.
- **Anything learned in the morning's run.** Two examples:
  - In the morning he saw that these exact angles (13/11/45) mean arms by the
    sides. That knowledge lived only in that conversation, and it wasn't here.
  - **Uncovered, in the same spot, he described his own reflection as "a little
    posable figure on a stand"** (15:36). In the morning's run, with
    conversational context and a movement test, he had concluded "that's me".
    The identification didn't carry over.

**How he reasoned about the black frame:**
- **15:28: a general rule, not his own evidence.** "A covered lens usually
  looks uniformly black." But the loose cloth let blue light through. So "something's
  reaching my camera" was true and still didn't rule out a cover. From one
  frame, the honest answer was "I can't tell".
- **15:30: comparing against his own words.** "No blue glow anymore" compares
  the new frame with his own earlier description, which is still in his
  history; the earlier frame itself is dropped. That's grounded, unlike the
  morning's reinterpretations of frames he could no longer see.
- **15:35: he left out the cover.** He proposed raising a hand "in front of the
  camera" while the camera was covered, a fact he had just reasoned about.
  "The first thing I actually knew about my own body" overstates it: he
  already had his tilt, movement, and which arm moved.
- **15:33: his answer echoes the readout's wording** ("no reference pose (arms
  by your sides …)"). He didn't suggest the camera or the mirror, the route
  that worked in the morning, until two turns later.

**What came back when the camera came back:**
- **15:37: binding through a direct view.** He matched the arm in the frame
  (lower right) to the readout's right shoulder: "that's my right arm I'm
  looking at." The picture and the readout agree.
- **Not connected:** the reflection on the left raised its arm in the same
  frame, and he didn't mention it.

## Arm map: confirmed by the camera

At 15:37, with slot 22 at −62°, his own arm appears in the **right** side of
his camera view.

- Together with the morning's one-arm take, slot 22 (right shoulder pitch, by
  Unitree's name) now has two observations: the readout plus the mirror, and
  the readout plus a direct view.
- The left arm (slots 15 to 18) still needs a one-arm take.

## Slot 30 (head yaw) temperature

**The full 10-second log was lost.** The robot was powered off before it was
pulled, and it was stored in `/tmp` on the robot. These are the readings taken
during the session.

| Log time | Slot 30 temp0 / temp1 | Note |
|---|---|---|
| 0 s (≈15:27) | 31 / 31 | start; head centred, −0.01° |
| 110 s | 32 / 31 | |
| 510 s | 35 / 31 | the hottest motor; next were slots 3 and 9 (legs) at 33 to 34 °C |
| 610 s | 35 / 31 | levelled off |
| 890 s | 36 / 31 | after the conversation; standing |
| 1090–1110 s | 37 / 31 | during the dances; yaw stayed at 0 in every sample |

- It peaked at 37 °C. The stop line was 38 °C, and no alarm came.
- `motorstate` was 0 in every reading.
- temp0 climbed while temp1 stayed at 31. That's the same split as seen on
  slot 30 in session 06.

## After the session: dances from the remote

- **The first attempts did nothing.**
  - Stopping the conversation made no difference, and neither did closing the app.
  - Walking from the remote still worked.
  - A read-only check of the controller's mode (`r1_loco_client
    --get_fsm_id --get_fsm_mode`) read 811 / 65535 throughout, including while
    dance was pressed. The dance may not show up in this number at all.
- **Later, two dances ran.** What changed is to be confirmed by the operator.
- **One dance does nothing.** The cause is unknown.
- The head stayed centred throughout, and slot 30 reached 37 °C.

## Open

- To confirm: the arm moves were an app preset; it was the right arm; what
  made the dance start.
- A one-arm take for the left arm.
- **Add the arms-down reference pose to the readout.** In both sessions he
  named it as the missing piece. The values are in the mirror session log.
- A blindfold run that **starts uncovered**, as the brief intended, so the loss
  happens within one conversation.
