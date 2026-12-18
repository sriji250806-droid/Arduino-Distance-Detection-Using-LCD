
#include <LiquidCrystal.h>

// LCD pins: RS, EN, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Ultrasonic sensor pins
#define TRIG_PIN 9
#define ECHO_PIN 10

// Buzzer pin
#define BUZZER_PIN 8

long duration;
float distance;

void setup() {

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.begin(16, 2);
  lcd.clear();

  Serial.begin(9600);

  lcd.setCursor(0, 0);
  lcd.print("SMART PARKING");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);
  lcd.clear();
}

void loop() {

  // Generate ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Read echo
  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // Check sensor response
  if (duration == 0) {

    lcd.setCursor(0, 0);
    lcd.print("Distance: ---   ");

    lcd.setCursor(0, 1);
    lcd.print("NO OBJECT FOUND ");

    noTone(BUZZER_PIN);

    delay(200);
    return;
  }

  // Calculate distance in cm
  distance = (duration * 0.0343) / 2;

  // Display distance
  lcd.setCursor(0, 0);
  lcd.print("Distance: ");
  lcd.print(distance, 1);
  lcd.print("cm   ");

  // SAFE: Above 100 cm
  if (distance > 100) {

    lcd.setCursor(0, 1);
    lcd.print("SAFE            ");

    noTone(BUZZER_PIN);
  }

  // SLOW: 51 to 100 cm
  else if (distance > 50) {

    lcd.setCursor(0, 1);
    lcd.print("SLOW            ");

    tone(BUZZER_PIN, 800, 100);
  }

  // WARNING: 21 to 50 cm
  else if (distance > 20) {

    lcd.setCursor(0, 1);
    lcd.print("WARNING         ");

    tone(BUZZER_PIN, 1500, 150);
  }

  // STOP: 20 cm or less
  else {

    lcd.setCursor(0, 1);
    lcd.print("STOP! TOO CLOSE ");

    tone(BUZZER_PIN, 2000);
  }

  // Serial monitor output
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(200);
}
