#include <Servo.h>
#include <SoftwareSerial.h>

// Ultrasonic sensor pins
const int tP_front = 4;
const int eP_front = 5;
const int tP_left  = 7;
const int eP_left  = 6;
const int tP_right = 13;
const int eP_right = 12;

// Servo pins
const int rotateServoPin = 9;
const int fireServoPin   = 10;

Servo rotateServo;
Servo fireServo;

int currentAngle = -1;
bool isFiring = false;

unsigned long lastRotateTime = 0;
const unsigned long rotateCooldown = 750;

unsigned long lastFireTime = 0;
const unsigned long fireCooldown = 3000;

// MP3 Module via DFPlayer Mini
SoftwareSerial mp3(A0, A1);  // RX, TX
bool isPlaying = false;

// Function to send raw command to DFPlayer
void sendCommand(uint8_t cmd, uint8_t param1, uint8_t param2) {
  uint8_t buf[10] = {0x7E, 0xFF, 0x06, cmd, 0x00, param1, param2, 0x00, 0x00, 0xEF};
  uint16_t checksum = 0 - (buf[1] + buf[2] + buf[3] + buf[4] + buf[5] + buf[6]);
  buf[7] = (checksum >> 8) & 0xFF;
  buf[8] = checksum & 0xFF;
  for (int i = 0; i < 10; i++) mp3.write(buf[i]);
}

void setup() {
  pinMode(tP_left, OUTPUT);
  pinMode(eP_left, INPUT);
  pinMode(tP_right, OUTPUT);
  pinMode(eP_right, INPUT);
  pinMode(tP_front, OUTPUT);
  pinMode(eP_front, INPUT);

  rotateServo.attach(rotateServoPin);
  fireServo.attach(fireServoPin);
  fireServo.write(20); // Start with relaxed fire servo

  Serial.begin(9600);
  mp3.begin(9600);

  delay(1000);
  sendCommand(0x3F, 0x00, 0x00); // Initialize DFPlayer
  delay(500);
  sendCommand(0x06, 0x00, 30);  // Set volume (0–30)
}

void loop() {
  unsigned long now = millis();

  float distLeft  = getDistance(tP_left, eP_left);
  float distRight = getDistance(tP_right, eP_right);
  float distFront = getDistance(tP_front, eP_front);

  Serial.print("F: "); Serial.print(distFront);
  Serial.print(" | L: "); Serial.print(distLeft);
  Serial.print(" | R: "); Serial.println(distRight);

  float minDist = min(distLeft, min(distRight, distFront));

  // 🎵 MP3 playback if target is within 100 cm
  if (minDist < 100) {
    if (!isPlaying) {
      sendCommand(0x11, 0x00, 0x01); // Loop 001.mp3
      isPlaying = true;
    }
  } else if (isPlaying) {
    sendCommand(0x16, 0x00, 0x00); // Stop playback
    isPlaying = false;
  }

  // 🔁 Rotate only when not firing and within 80 cm
   if (!isFiring && minDist < 80 && now - lastRotateTime > rotateCooldown) {
    int targetAngle = getTargetAngle(distLeft, distFront, distRight);
    if (abs(targetAngle - currentAngle) > 5) {
      rotateServo.write(targetAngle);
      currentAngle = targetAngle;
      lastRotateTime = now;
    }
  }

  // 🔫 Fire only if closer than 40 cm and cooldown passed
  if (minDist < 40 && now - lastFireTime > fireCooldown) {
    fire();
    lastFireTime = now;

    // 🔁 Ensure MP3 keeps playing after firing
    if (isPlaying) {
      delay(200);
      sendCommand(0x11, 0x00, 0x01); // Restart looping track
    }
  }
}

float getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return 999;  // If nothing detected
  return duration / 29.0 / 2.0;
}

// Determines angle based on closest direction (with 2cm buffer)
int getTargetAngle(float distLeft, float distFront, float distRight) {
  if (distFront < distLeft - 2 && distFront < distRight - 2) return 5;
  else if (distLeft < distRight - 2 && distLeft < distFront - 2) return 85;
  else if (distRight < distLeft - 2 && distRight < distFront - 2) return 175;
  return 0;
}

// Fires servo trigger by pulling back and releasing
void fire() {
  isFiring = true;
  fireServo.write(20);
  delay(300);
  fireServo.write(100);
  delay(500);
  fireServo.write(20);
  delay(150);
  isFiring = false;
}