#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define BUZZER 5
#define RESET_BTN 4

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const byte sensor1 = 2;
const byte sensor2 = 3;

int peopleCount = 0;

enum State { IDLE, WAIT_S2, WAIT_S1 };
State state = IDLE;

unsigned long triggerTime = 0;
const unsigned long TIMEOUT = 2000;

void updateDisplay() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 10);
  display.println("Student Inside");
  display.setTextSize(3);
  display.setCursor(45, 30);
  display.println(peopleCount);
  display.display();
}

void setup() {
  pinMode(sensor1, INPUT);
  pinMode(sensor2, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RESET_BTN, INPUT_PULLUP);

  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (1);
  }

  // Startup beep
  digitalWrite(BUZZER, HIGH);
  delay(100);
  digitalWrite(BUZZER, LOW);

  triggerTime = millis(); // ← শুরুতেও millis() দিয়ে set

  updateDisplay();
}

void loop() {

  // Reset button
  if (digitalRead(RESET_BTN) == LOW) {
    delay(50);
    if (digitalRead(RESET_BTN) == LOW) {

      peopleCount = 0;
      state = IDLE;
      triggerTime = millis(); // ← এখানেই fix

      digitalWrite(BUZZER, HIGH);
      delay(100);
      digitalWrite(BUZZER, LOW);
      delay(100);
      digitalWrite(BUZZER, HIGH);
      delay(100);
      digitalWrite(BUZZER, LOW);

      display.clearDisplay();
      display.setTextSize(2);
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(20, 20);
      display.println("RESET!");
      display.setTextSize(1);
      display.setCursor(25, 45);
      display.println("Count = 0");
      display.display();

      Serial.println("RESET");
      delay(1000);

      updateDisplay();

      while (digitalRead(RESET_BTN) == LOW);
      delay(50);
    }
  }

  bool s1 = (digitalRead(sensor1) == LOW);
  bool s2 = (digitalRead(sensor2) == LOW);

  if (state != IDLE && millis() - triggerTime > TIMEOUT) {
    state = IDLE;
  }

  switch (state) {

    case IDLE:
      if (s1 && !s2) {
        state = WAIT_S2;
        triggerTime = millis();
      }
      else if (s2 && !s1) {
        state = WAIT_S1;
        triggerTime = millis();
      }
      break;

    case WAIT_S2:
      if (s2) {
        peopleCount++;

        digitalWrite(BUZZER, HIGH);
        delay(200);
        digitalWrite(BUZZER, LOW);

        Serial.print("ENTERED : ");
        Serial.println(peopleCount);
        updateDisplay();

        while (digitalRead(sensor1) == LOW ||
               digitalRead(sensor2) == LOW);
        delay(100);
        state = IDLE;
      }
      break;

    case WAIT_S1:
      if (s1) {
        if (peopleCount > 0) peopleCount--;

        digitalWrite(BUZZER, HIGH);
        delay(400);
        digitalWrite(BUZZER, LOW);

        Serial.print("EXITED : ");
        Serial.println(peopleCount);
        updateDisplay();

        while (digitalRead(sensor1) == LOW ||
               digitalRead(sensor2) == LOW);
        delay(100);
        state = IDLE;
      }
      break;
  }
}