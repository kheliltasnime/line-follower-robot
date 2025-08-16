#include <Servo.h>
#include <NewPing.h>

// === MOTEURS ===
// Moteur droit
const int ENA = 3;
const int IN1 = 7;
const int IN2 = 6;

// Moteur gauche
const int ENB = 11;
const int IN3 = 5;
const int IN4 = 4;

// === CAPTEUR ULTRASON ===
#define trig_pin A1
#define echo_pin A2
#define maximum_distance 200
NewPing sonar(trig_pin, echo_pin, maximum_distance);

// === SERVO ===
Servo servo_motor;

// === CAPTEURS TCRT5000 ===
#define IRSensorLeft A5
#define IRSensorRight A4

boolean goesForward = false;
int distance = 100;

void setup() {
  // Moteurs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Capteurs ligne
  pinMode(IRSensorLeft, INPUT);
  pinMode(IRSensorRight, INPUT);

  // Servo
  servo_motor.attach(10);
  servo_motor.write(115);

  delay(2000);
  distance = readPing();
  delay(100);
  distance = readPing();
  delay(100);
  distance = readPing();
  delay(100);
  distance = readPing();
  delay(100);
}

void loop() {
  int distanceRight = 0;
  int distanceLeft = 0;
  delay(50);

  // Lire les capteurs ligne
  int leftIR = digitalRead(IRSensorLeft);
  int rightIR = digitalRead(IRSensorRight);

  // Si les deux capteurs voient du blanc → arrêt (hors ligne)
  if (leftIR == HIGH && rightIR == HIGH) {
    moveStop();
    return;
  }

  // Ajustement de trajectoire selon capteurs ligne
  if (leftIR == LOW && rightIR == HIGH) {
    // ligne détectée à gauche → tourner légèrement à gauche
    turnSlightLeft();
    return;
  } else if (leftIR == HIGH && rightIR == LOW) {
    // ligne détectée à droite → tourner légèrement à droite
    turnSlightRight();
    return;
  }

  // Si obstacle détecté
  if (distance <= 45) {
    moveStop();
    delay(300);
    moveBackward();
    delay(400);
    moveStop();
    delay(300);
    distanceRight = lookRight();
    delay(300);
    distanceLeft = lookLeft();
    delay(300);
    if (distanceRight >= distanceLeft) {
      turnRight();
    } else {
      turnLeft();
    }
    moveStop();
  } else {
    moveForward();
  }

  distance = readPing();
}

// === Fonctions ultrason et servo ===
int lookRight() {
  servo_motor.write(50);
  delay(500);
  int distance = readPing();
  delay(100);
  servo_motor.write(115);
  return distance;
}

int lookLeft() {
  servo_motor.write(170);
  delay(500);
  int distance = readPing();
  delay(100);
  servo_motor.write(115);
  return distance;
}

int readPing() {
  delay(70);
  int cm = sonar.ping_cm();
  if (cm == 0) {
    cm = 250;
  }
  return cm;
}

// === Fonctions moteurs ===
void moveStop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void moveForward() {
  goesForward = true;
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
}

void moveBackward() {
  goesForward = false;
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
  delay(300);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
  delay(300);
}

void turnSlightRight() {
  // tourner légèrement vers la droite (ralentir moteur droit)
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 100); // moteur droit ralenti
  analogWrite(ENB, 200); // moteur gauche vitesse normale
}

void turnSlightLeft() {
  // tourner légèrement vers la gauche (ralentir moteur gauche)
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 200); // moteur droit vitesse normale
  analogWrite(ENB, 100); // moteur gauche ralenti
}