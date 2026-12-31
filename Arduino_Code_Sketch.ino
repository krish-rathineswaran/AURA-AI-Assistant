#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int greenLed = 6;
const int blueLed = 7;
const int buttonPin = 8;
const int buzzerPin = 9;

void setup() {
  Serial.begin(9600);
  pinMode(greenLed, OUTPUT);
  pinMode(blueLed, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  setReadyState();
}

void setReadyState() {
  digitalWrite(greenLed, HIGH);
  digitalWrite(blueLed, LOW);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("AURA Ready");
  lcd.setCursor(0, 1);
  lcd.print("Press button...");
}

void beep(int duration) {
  digitalWrite(buzzerPin, HIGH);
  delay(duration);
  digitalWrite(buzzerPin, LOW);
}

void scrollText(String text) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("AURA Answer:");
  
  // Pad text with spaces so it scrolls smoothly off screen
  text = "                " + text + "                ";
  for (int i = 0; i < text.length() - 16; i++) {
    lcd.setCursor(0, 1);
    lcd.print(text.substring(i, i + 16));
    delay(280); // Scroll speed
  }
}

void loop() {
  // Check if button is pressed
  if (digitalRead(buttonPin) == LOW) {
    delay(50); // Debounce
    if (digitalRead(buttonPin) == LOW) {
      beep(100);
      digitalWrite(greenLed, LOW);
      digitalWrite(blueLed, HIGH); // Thinking mode
      
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Type question");
      lcd.setCursor(0, 1);
      lcd.print("on computer...");

      // Send trigger signal to Python
      Serial.println("ASK");

      // Wait for Python's response
      while (Serial.available() == 0) {
        delay(50);
      }

      String response = Serial.readStringUntil('\n');
      response.trim();

      beep(80);
      delay(80);
      beep(80);

      scrollText(response);
      setReadyState();
    }
  }
}
