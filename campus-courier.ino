// Line-following car with 5-channel IR array and optional obstacle stop.
// IR sensors: S1 (far left) on A0 ... S5 (far right) on A4

// ================= IR ARRAY (5 sensors) =================
const uint8_t irPins[5] = {A0, A1, A2, A3, A4};

// Set to true if your module outputs HIGH on the black line,
// false if it outputs LOW on the black line.
const bool LINE_IS_HIGH = true;

// Weights from far left to far right. Position 0 = line centered.
const int8_t weights[5] = {-4, -2, 0, 2, 4};

// ================= ULTRASONIC (optional obstacle stop) =================
#define trigPin 3
#define echoPin 2
const bool USE_OBSTACLE_STOP = true;
const int  OBSTACLE_CM = 15;

// ================= MOTOR DRIVER =================
// IN1/IN2 + ENA = right motor, IN3/IN4 + ENB = left motor
#define IN1 10
#define IN2 9
#define IN3 8
#define IN4 7
#define ENA 11
#define ENB 6

// ================= TUNING =================
int baseSpeed = 120;      // cruising speed (0-255)
float Kp = 10.0;          // proportional gain: raise if it reacts too slowly
float Kd = 15.0;          // derivative gain: raise if it wobbles
int maxSpeed = 200;
int searchSpeed = 110;    // spin speed when the line is lost

const bool DEBUG_SERIAL = false;   // set true to print sensor states at 9600 baud

float lastError = 0;
unsigned long lastObstacleCheck = 0;
bool obstacleAhead = false;

// ================= PROTOTYPES =================
int  getDistance();
void setMotors(int left, int right);
void driveMotor(uint8_t en, uint8_t inA, uint8_t inB, int speed);
void stopCar();

// ---------------- SETUP ----------------
void setup() {
  for (int i = 0; i < 5; i++) pinMode(irPins[i], INPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  stopCar();
  delay(800);

  if (DEBUG_SERIAL) Serial.begin(9600);
}

// ---------------- LOOP ----------------
void loop() {
  // Check for obstacles every 100 ms
  if (USE_OBSTACLE_STOP && millis() - lastObstacleCheck > 100) {
    lastObstacleCheck = millis();
    int d = getDistance();
    obstacleAhead = (d > 0 && d < OBSTACLE_CM);
  }
  if (obstacleAhead) {
    stopCar();
    return;
  }

  // Read the IR array
  int activeCount = 0;
  int sum = 0;
  uint8_t bits = 0;

  for (int i = 0; i < 5; i++) {
    bool onLine = (digitalRead(irPins[i]) == (LINE_IS_HIGH ? HIGH : LOW));
    if (onLine) {
      activeCount++;
      sum += weights[i];
      bits |= (1 << (4 - i));   // S1 is the leftmost bit when printed
    }
  }

  if (DEBUG_SERIAL) {
    for (int b = 4; b >= 0; b--) Serial.print((bits >> b) & 1);
    Serial.println();
    delay(100);
  }

  // No line seen: spin toward the side where it was last seen
  if (activeCount == 0) {
    if (lastError < 0) setMotors(-searchSpeed, searchSpeed);   // line was left
    else               setMotors(searchSpeed, -searchSpeed);   // line was right
    return;
  }

  // All sensors on the line (junction or thick marker): go straight
  if (activeCount == 5) {
    setMotors(baseSpeed, baseSpeed);
    return;
  }

  // PD control on the weighted position
  float error = (float)sum / activeCount;           // -4 ... +4
  float correction = Kp * error + Kd * (error - lastError);
  lastError = error;

  int leftSpeed  = baseSpeed + (int)correction;
  int rightSpeed = baseSpeed - (int)correction;

  leftSpeed  = constrain(leftSpeed,  -maxSpeed, maxSpeed);
  rightSpeed = constrain(rightSpeed, -maxSpeed, maxSpeed);

  setMotors(leftSpeed, rightSpeed);
}

// ---------------- ULTRASONIC ----------------
int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 12000);   // ~2 m max
  if (duration == 0) return 200;
  return (int)(duration * 0.034 / 2);
}

// ---------------- MOTORS ----------------
// speed: -255 (full reverse) ... +255 (full forward)
void setMotors(int left, int right) {
  driveMotor(ENB, IN3, IN4, left);
  driveMotor(ENA, IN1, IN2, right);
}

void driveMotor(uint8_t en, uint8_t inA, uint8_t inB, int speed) {
  if (speed >= 0) {
    digitalWrite(inA, HIGH);
    digitalWrite(inB, LOW);
  } else {
    digitalWrite(inA, LOW);
    digitalWrite(inB, HIGH);
    speed = -speed;
  }
  analogWrite(en, constrain(speed, 0, 255));
}

void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
