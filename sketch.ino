#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD address
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensor pins
#define TRIG 9
#define ECHO 10

// LED pins
#define GREEN 2
#define YELLOW 3
#define RED 4

// Buzzer pin
#define BUZZER 5

// Tank measurement
const float EMPTY_DISTANCE = 400.0;
const float FULL_DISTANCE = 4.0;

void setup() {

  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(GREEN, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(RED, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("WATER LEVEL");
  lcd.setCursor(0, 1);
  lcd.print("INDICATOR");
  delay(2000);

  lcd.clear();
}

void loop() {

  // Ultrasonic sensor reading

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0) {

    lcd.setCursor(0, 0);
    lcd.print("SENSOR ERROR    ");

    lcd.setCursor(0, 1);
    lcd.print("CHECK CONNECTION");

    digitalWrite(GREEN, LOW);
    digitalWrite(YELLOW, LOW);
    digitalWrite(RED, LOW);
    noTone(BUZZER);

    delay(500);
    return;
  }

  // Calculate distance

  float distance = duration * 0.0343 / 2.0;

  // Calculate water percentage

  float percentage =
    (EMPTY_DISTANCE - distance) /
    (EMPTY_DISTANCE - FULL_DISTANCE) * 100.0;

  percentage = constrain(percentage, 0, 100);

  int waterLevel = (int)(percentage + 0.5);

  // Turn OFF all LEDs

  digitalWrite(GREEN, LOW);
  digitalWrite(YELLOW, LOW);
  digitalWrite(RED, LOW);
  noTone(BUZZER);

  // LCD Display

  lcd.setCursor(0, 0);
  lcd.print("Water Level:    ");

  lcd.setCursor(0, 1);
  lcd.print(waterLevel);
  lcd.print("% ");

  // Water level indication

  if (waterLevel >= 95) {

    lcd.print("FULL");

    digitalWrite(GREEN, HIGH);
    digitalWrite(YELLOW, HIGH);
    digitalWrite(RED, HIGH);

    tone(BUZZER, 1000);

  }

  else if (waterLevel >= 75) {

    lcd.print("HIGH");

    digitalWrite(GREEN, HIGH);
    digitalWrite(YELLOW, HIGH);
    digitalWrite(RED, HIGH);

  }

  else if (waterLevel >= 50) {

    lcd.print("MEDIUM");

    digitalWrite(GREEN, HIGH);
    digitalWrite(YELLOW, HIGH);

  }

  else if (waterLevel >= 25) {

    lcd.print("LOW");

    digitalWrite(GREEN, HIGH);

  }

  else {

    lcd.print("VERY LOW");

  }

  // Serial Monitor

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Water Level: ");
  Serial.print(waterLevel);
  Serial.println("%");

  delay(500);
}
