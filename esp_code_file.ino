#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define TRIG_PIN 5 
#define ECHO_PIN 18
#define SERVO_PIN 13
#define BUZZER_PIN 26 
#define LED_PIN 27

Servo radarServo;
LiquidCrystal_I2C lcd(0x27,16, 2);

long duration;
int distance;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  radarServo.attach(SERVO_PIN);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Radar System");
  delay(2000);
  lcd.clear();
}

void loop() {
  for (int angle = 0; angle <= 180; angle += 2) {
    radarServo.write(angle);
    distance = getDistance();
    alertSystem(distance);
    displayData(angle, distance);
    delay(40);
  }
}

int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);
  int dist = duration * 0.034 / 2;

  if(dist > 200) dist = 200;
  return dist;
}

void alertSystem(int dist) {
  if (dist > 0 && dist <= 20) {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }
}

void displayData(int angle, int dist)
{
  lcd.setCursor(0, 0);
  lcd.print("Angle; ");
  lcd.print(angle);
  lcd.print("  ");

  lcd.setCursor(0, 1);
  lcd.print("Dist: ");
  lcd.print(dist);
  lcd.print(" cm  ");
}

