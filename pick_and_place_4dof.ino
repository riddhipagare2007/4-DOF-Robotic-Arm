/*
  4-DOF pick-and-place arm (4 x SG90) on Arduino Uno
  Wiring: orange signal wires -> D3 base, D5 shoulder, D6 elbow, D9 gripper
          red -> + rail (5V), brown -> - rail (GND), Arduino GND tied to rail GND

  Sequence (repeats CYCLES times, then the arm stays at home and stops):
    1. Gripper opens while the base turns to the pick side
    2. Arm goes down with the gripper still open
    3. Gripper closes on the object (picks it)
    4. Arm lifts, base turns 180 degrees to the place side, arm goes down
    5. Gripper opens again (places the object)
    6. Arm lifts, gripper CLOSES fully, arm returns home

  All joints move together in 1-degree steps with the same delay,
  so the speed is constant and slow. Change STEP_DELAY_MS to adjust it.

  ORDER OF EVERY POSE ARRAY: { base, shoulder, elbow, gripper }
*/

#include <Servo.h>

const uint8_t N = 4;
const uint8_t PINS[N] = {3, 5, 6, 9};

Servo servos[N];

// ---------- SPEED ----------
// 40 ms per degree = about 25 degrees per second (slow). Bigger = slower.
const unsigned int STEP_DELAY_MS = 40;

// ---------- NUMBER OF PICK-AND-PLACE CYCLES ----------
const int CYCLES = 5;

// ---------- HOLD TIME ----------
// How long the gripper keeps squeezing the ball after closing, before the arm lifts.
const unsigned int HOLD_TIME_MS = 2000;

// ---------- LIMITS ----------
const int MIN_ANGLE[N] = {   0,   0,   0,   0 };
const int MAX_ANGLE[N] = { 180, 180, 180, 180 };

// ---------- GRIPPER ANGLES (for the matchbox) ----------
const int GRIP_OPEN   = 120;   // going down to the box
const int GRIP_HOLD   = 140;   // picking and holding the box (if the servo buzzes, lower it)
const int GRIP_PLACE  = 100;   // placing the box back: jaws open to release it
const int GRIP_CLOSED = 120;   // gripper closed with nothing in it, at the end of each cycle

// ---------- POSES ----------
const int HOME[N]          = {  90,  90,  90, GRIP_CLOSED };

const int ABOVE_PICK[N]    = {   0,  90,  70, GRIP_OPEN   };
const int AT_PICK[N]       = {   0,  70, 100, GRIP_OPEN   };
const int PICK_GRIP[N]     = {   0,  70, 100, GRIP_HOLD   };
const int PICK_LIFT[N]     = {   0,  90,  70, GRIP_HOLD   };

const int ABOVE_PLACE[N]   = { 180,  90,  70, GRIP_HOLD   };
const int AT_PLACE[N]      = { 180,  70, 100, GRIP_HOLD   };
const int PLACE_RELEASE[N] = { 180,  70, 100, GRIP_PLACE  };
const int PLACE_LIFT[N]    = { 180,  90,  70, GRIP_PLACE  };
const int PLACE_CLOSE[N]   = { 180,  90,  70, GRIP_CLOSED };

int current[N];

int limited(uint8_t i, int angle) {
  return constrain(angle, MIN_ANGLE[i], MAX_ANGLE[i]);
}

// Move all four servos together to the target pose at a constant speed.
void moveTo(const int target[N]) {
  int start[N];
  int goal[N];
  int steps = 0;

  for (uint8_t i = 0; i < N; i++) {
    start[i] = current[i];
    goal[i]  = limited(i, target[i]);
    int diff = abs(goal[i] - start[i]);
    if (diff > steps) steps = diff;
  }

  if (steps == 0) return;

  for (int s = 1; s <= steps; s++) {
    for (uint8_t i = 0; i < N; i++) {
      int pos = start[i] + (int)((long)(goal[i] - start[i]) * s / steps);
      servos[i].write(pos);
    }
    delay(STEP_DELAY_MS);
  }

  for (uint8_t i = 0; i < N; i++) {
    current[i] = goal[i];
  }
}

void setup() {
  // Start every servo at HOME, one after another, to avoid a big current spike.
  for (uint8_t i = 0; i < N; i++) {
    current[i] = limited(i, HOME[i]);
    servos[i].write(current[i]);
    servos[i].attach(PINS[i], 500, 2400);
    delay(400);
  }
  delay(1000);
}

void runCycle() {
  // 1. Turn to the pick side, gripper opens
  moveTo(ABOVE_PICK);

  // 2. Go down with the gripper open
  moveTo(AT_PICK);

  // 3. Close on the object and lift it
  moveTo(PICK_GRIP);
  delay(HOLD_TIME_MS);          // keep holding the ball for a while before lifting
  moveTo(PICK_LIFT);

  // 4. Turn 180 degrees and go down
  moveTo(ABOVE_PLACE);
  moveTo(AT_PLACE);

  // 5. Place the object (gripper open) and lift
  moveTo(PLACE_RELEASE);
  delay(1000);
  moveTo(PLACE_LIFT);

  // 6. Close the gripper fully and return home
  moveTo(PLACE_CLOSE);
  delay(300);
  moveTo(HOME);
  delay(1000);
}

void loop() {
  static bool finished = false;

  if (finished) {
    return;                 // all cycles done: arm stays at HOME
  }

  for (int c = 0; c < CYCLES; c++) {
    runCycle();
  }

  finished = true;
}
