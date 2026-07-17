// ── Motor Pins L298N #1 Front ─────────
#define FL_IN1  26
#define FL_IN2  27
#define FR_IN3  14
#define FR_IN4  12
#define FL_EN   33
#define FR_EN   32

// ── Motor Pins L298N #2 Rear ──────────
#define RL_IN1  25
#define RL_IN2  13
#define RR_IN3   5
#define RR_IN4  18
#define RL_EN   19
#define RR_EN   21

// ── Buzzer + LED ──────────────────────
#define BUZZER   4
#define LED_RED  2
#define LED_GRN 15

// ── Motor Speeds ──────────────────────
int spd_FL = 200;
int spd_FR = 200;
int spd_RL = 200;
int spd_RR = 200;

// ── Set PWM speed to all motors ───────
void setSpeed() {
  ledcWrite(FL_EN, spd_FL);
  ledcWrite(FR_EN, spd_FR);
  ledcWrite(RL_EN, spd_RL);
  ledcWrite(RR_EN, spd_RR);
}

void moveForward() {
  digitalWrite(FL_IN1, HIGH); digitalWrite(FL_IN2, LOW);
  digitalWrite(FR_IN3, HIGH); digitalWrite(FR_IN4, LOW);
  digitalWrite(RL_IN1, HIGH); digitalWrite(RL_IN2, LOW);
  digitalWrite(RR_IN3, HIGH); digitalWrite(RR_IN4, LOW);
  setSpeed();
}

void moveBackward() {
  digitalWrite(FL_IN1, LOW);  digitalWrite(FL_IN2, HIGH);
  digitalWrite(FR_IN3, LOW);  digitalWrite(FR_IN4, HIGH);
  digitalWrite(RL_IN1, LOW);  digitalWrite(RL_IN2, HIGH);
  digitalWrite(RR_IN3, LOW);  digitalWrite(RR_IN4, HIGH);
  setSpeed();
}

void turnLeft() {
  // Left side backward right side forward
  digitalWrite(FL_IN1, LOW);  digitalWrite(FL_IN2, HIGH);
  digitalWrite(FR_IN3, HIGH); digitalWrite(FR_IN4, LOW);
  digitalWrite(RL_IN1, LOW);  digitalWrite(RL_IN2, HIGH);
  digitalWrite(RR_IN3, HIGH); digitalWrite(RR_IN4, LOW);
  setSpeed();
}

void turnRight() {
  // Left side forward right side backward
  digitalWrite(FL_IN1, HIGH); digitalWrite(FL_IN2, LOW);
  digitalWrite(FR_IN3, LOW);  digitalWrite(FR_IN4, HIGH);
  digitalWrite(RL_IN1, HIGH); digitalWrite(RL_IN2, LOW);
  digitalWrite(RR_IN3, LOW);  digitalWrite(RR_IN4, HIGH);
  setSpeed();
}

void stopCar() {
  digitalWrite(FL_IN1, LOW); digitalWrite(FL_IN2, LOW);
  digitalWrite(FR_IN3, LOW); digitalWrite(FR_IN4, LOW);
  digitalWrite(RL_IN1, LOW); digitalWrite(RL_IN2, LOW);
  digitalWrite(RR_IN3, LOW); digitalWrite(RR_IN4, LOW);
  ledcWrite(FL_EN, 0);
  ledcWrite(FR_EN, 0);
  ledcWrite(RL_EN, 0);
  ledcWrite(RR_EN, 0);
}

void doBuzz() {
  digitalWrite(LED_RED, HIGH);
  digitalWrite(BUZZER, HIGH);
  delay(2000);
  digitalWrite(BUZZER, LOW);
  digitalWrite(LED_RED, LOW);
}

void parseCommand(String cmd) {
  cmd.trim();

  if (cmd == "F") {              // Up button
    moveForward();
    digitalWrite(LED_GRN, HIGH);

  } else if (cmd == "B") {       // Down button
    moveBackward();
    digitalWrite(LED_GRN, HIGH);

  } else if (cmd == "L") {       // Left button
    turnLeft();
    digitalWrite(LED_GRN, HIGH);

  } else if (cmd == "R") {       // Right button
    turnRight();
    digitalWrite(LED_GRN, HIGH);

  } else if (cmd == "S") {
    stopCar();
    digitalWrite(LED_GRN, LOW);

  } else if (cmd == "BUZZ") {
    doBuzz();

  } else if (cmd.startsWith("SPD:")) {
    int v1=0, v2=0, v3=0, v4=0;
    sscanf(cmd.c_str(),
      "SPD:%d:%d:%d:%d", &v1, &v2, &v3, &v4);

    spd_FL = constrain(v1, 0, 255);
    spd_FR = constrain(v2, 0, 255);
    spd_RL = constrain(v3, 0, 255);
    spd_RR = constrain(v4, 0, 255);
    setSpeed();

  } else if (cmd.startsWith("MSPD:")) {
    int v1=0, v2=0, v3=0, v4=0;
    sscanf(cmd.c_str(),
      "MSPD:%d:%d:%d:%d", &v1, &v2, &v3, &v4);

    spd_FL = constrain(v1, 0, 255);
    spd_FR = constrain(v2, 0, 255);
    spd_RL = constrain(v3, 0, 255);
    spd_RR = constrain(v4, 0, 255);
    setSpeed();
  }
}
void setup() {
  // RX0=GPIO3 receives from ESP32-CAM TX0=GPIO1
  // TX0=GPIO1 sends to ESP32-CAM RX0=GPIO3
  Serial.begin(9600);

  // Direction pins
  int dirPins[] = {
    FL_IN1, FL_IN2, FR_IN3, FR_IN4,
    RL_IN1, RL_IN2, RR_IN3, RR_IN4
  };
  for (int p : dirPins) {
    pinMode(p, OUTPUT);
    digitalWrite(p, LOW);
  }

  // PWM setup — new v3.x API
  ledcAttach(FL_EN, 1000, 8);
  ledcAttach(FR_EN, 1000, 8);
  ledcAttach(RL_EN, 1000, 8);
  ledcAttach(RR_EN, 1000, 8);

  // Buzzer + LED
  pinMode(BUZZER,  OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GRN, OUTPUT);

  // Blink green = ready
  digitalWrite(LED_GRN, HIGH);
  delay(500);
  digitalWrite(LED_GRN, LOW);
}

void loop() {
  // Read command from ESP32-CAM via RX0
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    parseCommand(cmd);
  }
}