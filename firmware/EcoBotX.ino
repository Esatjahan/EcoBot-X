#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "EcoBotX"
#define BLYNK_AUTH_TOKEN    "YOUR_BLYNK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// WiFi
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Motor driver
const int IN1 = 21, IN2 = 27, ENA = 4;
const int IN3 = 18, IN4 = 19, ENB = 5;

// Ultrasonic
const int trigPin = 12;
const int echoPin = 14;

Servo servoSensor;
const int servoSensorPin = 32;

// Robotic arm
Servo leftArm;
Servo rightArm;
Servo centerArm;

const int leftArmPin   = 25;
const int rightArmPin  = 26;
const int centerArmPin = 33;

int leftArmPos = 90;
int rightArmPos = 10;
const int centerArmUp = 110;

// IR trash sensors
const int centerIR = 34;
const int leftIR   = 35;
const int rightIR  = 36;

// Metal sensor and buzzer
const int metalSensorPin = 23;
const int buzzerPin = 13;

// Soil moisture
const int soilPin = 39;
const int soilDryADC = 1023;
const int soilWetADC = 485;

// Runtime variables
int mode = 0; // 0 = Manual, 1 = Autonomous
String movementCommand = "S";

  display.display();
}

// Motor control
void setMotor(int leftSpeed, int rightSpeed) {
  leftSpeed = constrain(leftSpeed, -255, 255);
  rightSpeed = constrain(rightSpeed, -255, 255);
  if (leftSpeed > 0) {
    digitalWrite(IN2, LOW);
  } else if (leftSpeed < 0) {
    digitalWrite(IN2, HIGH);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);

  analogWrite(ENA, abs(leftSpeed));

  if (rightSpeed > 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else if (rightSpeed < 0) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }

  analogWrite(ENB, abs(rightSpeed));
}

void stopMotors() {
  setMotor(0, 0);
}

void moveForward(int speed = 170) {
  setMotor(speed, speed);
}

void moveBackward(int speed = 170) {
  setMotor(-speed, -speed);
}

void turnLeft(int speed = 160) {
  setMotor(-speed, speed);
}

void turnRight(int speed = 160) {
  setMotor(speed, -speed);
}

// Ultrasonic distance
long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return 999;
  }

  long dist = duration * 0.034 / 2;

  if (dist < 3) {
    return 999;
  }

  return dist;
}

long measureAtAngle(int angle) {
  servoSensor.write(angle);
  delay(250);
  return getDistance();
}

// Blynk controls
BLYNK_WRITE(V1) {
  mode = param.asInt();
}

BLYNK_WRITE(V2) {
  int val = param.asInt();

  if (val == 5) {
    stopFlag = true;
    movementCommand = "S";
  } else {
    stopFlag = false;

    switch (val) {
      case 0:
        movementCommand = "S";
        break;
      case 1:
        movementCommand = "F";
        break;
      case 2:
        movementCommand = "B";
        break;
      case 3:
        movementCommand = "L";
        break;
      case 4:
        movementCommand = "R";
        break;
      default:
        movementCommand = "S";
  }
    digitalWrite(IN1, LOW);
        break;
    }
  }
}
    digitalWrite(IN1, HIGH);


// Arm functions
  }

void resetArm() {
  leftArmPos = 90;
    display.setCursor(0, 35);
    display.println(line2);
  if (line2.length() > 0) {
bool stopFlag = false;
  display.println(line1);
  rightArmPos = 10;
unsigned long lastReconnectAttempt = 0;
  display.setCursor(0, 15);

  display.setTextSize(1);
const unsigned long telemetryInterval = 2000;
  display.setTextColor(SSD1306_WHITE);
// OLED helper
  display.clearDisplay();
void showStatus(const String &line1, const String &line2 = "") {
  leftArm.write(leftArmPos);
  rightArm.write(rightArmPos);

  centerArm.write(centerArmUp);
unsigned long lastTelemetryTime = 0;

}

void collectAndDropTrash(bool metalDetected) {
  stopMotors();


  if (metalDetected) {

    showStatus("Metal detected", "Pickup sequence");
    tone(buzzerPin, 1000, 500);
  } else {

    showStatus("Trash detected", "Pickup sequence");
  }


  // Lower arm
  for (int pos = centerArmUp; pos >= 50; pos -= 5) {
    centerArm.write(pos);

    delay(50);
  }


  // Close gripper
  for (int i = 0; i < 16; i++) {

    leftArm.write(leftArmPos);
    rightArm.write(rightArmPos);


    leftArmPos -= 5;
    rightArmPos += 5;


    delay(50);
  }


  delay(300);

  // Lift arm
  for (int pos = 50; pos <= centerArmUp; pos += 5) {

    centerArm.write(pos);
    delay(50);

  }

  delay(300);


  // Different release angles for metal and non-metal
  int dumpAngle = metalDetected ? 145 : 130;


  for (int pos = centerArmUp; pos <= dumpAngle; pos += 3) {
    centerArm.write(pos);

    delay(40);
  }


  delay(300);

  // Open gripper
  for (int i = 0; i < 16; i++) {
    leftArm.write(leftArmPos);
    rightArm.write(rightArmPos);

    leftArmPos += 5;

    rightArmPos -= 5;

    delay(50);
  }

  delay(500);


  // Return arm
  for (int pos = dumpAngle; pos >= centerArmUp; pos -= 3) {
    centerArm.write(pos);

    delay(40);

  }


  resetArm();
  showStatus("EcoBot-X Ready");

}


// Sensor functions

bool isMetalDetected() {

  return digitalRead(metalSensorPin) == LOW;

}


bool isTrashDetected() {
  int c = digitalRead(centerIR);

  int l = digitalRead(leftIR);
  int r = digitalRead(rightIR);

  return (c == LOW) && ((l == LOW) || (r == LOW));
}


int readSoilPercent() {
  long sum = 0;


  for (int i = 0; i < 3; i++) {
    int raw = analogRead(soilPin);


    raw = constrain(raw, soilWetADC, soilDryADC);

    int moisture = map(raw, soilWetADC, soilDryADC, 100, 0);


    sum += moisture;


    delay(75);
  }

  return sum / 3;

}

String soilBand(int moisturePercent) {

  if (moisturePercent > 60) {
    return "Wet";
  }


  if (moisturePercent > 20) {
    return "Moderate";

  }

  return "Dry";

}

void sendTelemetry() {

  int moisture = readSoilPercent();
  bool metal = isMetalDetected();


  Serial.print("Soil: ");
  Serial.print(moisture);
  Serial.print("%, Band: ");

  Serial.print(soilBand(moisture));
  Serial.print(", Metal: ");
  Serial.println(metal ? "Yes" : "No");


  if (WiFi.status() == WL_CONNECTED) {
    Blynk.virtualWrite(V3, moisture);

    Blynk.virtualWrite(V4, soilBand(moisture));
    Blynk.virtualWrite(V5, metal ? 1 : 0);
    Blynk.virtualWrite(V6, mode == 0 ? "Manual" : "Autonomous");

  }

  showStatus("Soil: " + String(moisture) + "%", "Band: " + soilBand(moisture));
}


// Setup
void setup() {
  Serial.begin(115200);


  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);

  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(centerIR, INPUT);
  pinMode(leftIR, INPUT);
  pinMode(rightIR, INPUT);


  pinMode(metalSensorPin, INPUT_PULLUP);

  pinMode(buzzerPin, OUTPUT);


  servoSensor.attach(servoSensorPin);

  servoSensor.write(90);


  leftArm.attach(leftArmPin);
  rightArm.attach(rightArmPin);

  centerArm.attach(centerArmPin);


  resetArm();


  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED initialization failed");

  } else {
    showStatus("EcoBot-X Ready", "System starting");

    delay(1500);
  }

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("EcoBot-X system initialized.");
}

// Main loop

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    Blynk.run();

  } else {
    unsigned long now = millis();


    if (now - lastReconnectAttempt > 5000) {

      Serial.println("Reconnecting WiFi...");
      WiFi.begin(ssid, pass);
      lastReconnectAttempt = now;

    }
  }


  unsigned long now = millis();

  if (now - lastTelemetryTime >= telemetryInterval) {

    sendTelemetry();
    lastTelemetryTime = now;
  }

  bool metalDetected = isMetalDetected();

  bool trashDetected = isTrashDetected();

  if (metalDetected) {
    showStatus("Metal detected", "Alert active");
    tone(buzzerPin, 1000, 300);

  }

  if (trashDetected) {
    collectAndDropTrash(metalDetected);
    delay(1500);
  }

  if (stopFlag) {
    stopMotors();
    showStatus("Manual STOP");
    return;
  }


  if (mode == 0) {
    if (movementCommand == "F") {
      moveForward();
    } else if (movementCommand == "B") {
      moveBackward();
    } else if (movementCommand == "L") {
      turnLeft();
    } else if (movementCommand == "R") {
      turnRight();
    } else {
      stopMotors();
    }
  } else {
    long front = measureAtAngle(90);

    Serial.print("Front distance: ");

    Serial.println(front);


    if (front < 20) {

      stopMotors();


      long leftDist = measureAtAngle(150);
      long rightDist = measureAtAngle(30);


      Serial.print("Left distance: ");

      Serial.println(leftDist);

      Serial.print("Right distance: ");
      Serial.println(rightDist);


      if (leftDist > rightDist) {
        turnLeft(160);

      } else {
        turnRight(160);

      }


      delay(500);
    } else {
      moveForward(170);

    }
  }
}
