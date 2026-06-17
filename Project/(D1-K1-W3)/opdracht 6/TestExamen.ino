// Dit is de minimale code om elk deel van mijn build te laten werken.


#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int JOYSTICK_SWWITCH_PIN = 2;
int BUTTON_PIN = 3;
int LED_RED_PIN = 5;
int LED_YELLOW_PIN = 6;
int LED_GREEN_PIN = 7;
int STEPPER_PIN_1 = 10;
int STEPPER_PIN_2 = 11;
int STEPPER_PIN_3 = 12;
int STEPPER_PIN_4 = 13;

int ANALOG_PIN_JOYSTICK_Y = A0;
int ANALOG_PIN_JOYSTICK_X = A1;
int ANALOG_PIN_POTENTIOMETER = A3;

unsigned long previousMillisCount = 0;
unsigned long previousMillisButton = 0;
unsigned long previousMillisPot = 0;
unsigned long previousMillisMotor = 0;
const long buttonCooldown = 50;
const long countCooldown = 100;
const long potCooldown = 250;
const long motorCooldown = 2;

int lastButtonState = HIGH;

int potValue;
int potValueRounded;

int step_number = 0;

int xValue;
int yValue;

int motorSpeed = 5;

int lifes = 3;
int score = 0;

void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_YELLOW_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);
  pinMode(ANALOG_PIN_JOYSTICK_Y, INPUT);
  pinMode(ANALOG_PIN_JOYSTICK_X, INPUT);
  pinMode(ANALOG_PIN_POTENTIOMETER, INPUT);
  pinMode(STEPPER_PIN_1, OUTPUT);
  pinMode(STEPPER_PIN_2, OUTPUT);
  pinMode(STEPPER_PIN_3, OUTPUT);
  pinMode(STEPPER_PIN_4, OUTPUT);

  display.begin(0x3C, true);

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);

  displayscreen();

  (LED_RED_PIN, LOW);
  (LED_YELLOW_PIN, LOW);
  (LED_GREEN_PIN, LOW);
  led();
}

void loop() {
  button();
  led();
  count();
  joystick();
  potentiometer();
  motor(false);
  delay(motorSpeed);
}

void displayscreen() {

  display.clearDisplay();

  display.setCursor(0, 0);
  display.println(lifes);

  display.setCursor(116, 0);
  display.println(score);

  display.setCursor(55, 15);
  display.println(potValueRounded);

  joystick();

  display.display();
}

void button() {
  unsigned long currentMillisButton = millis();

  if (currentMillisButton - previousMillisButton >= buttonCooldown) {
    previousMillisButton = currentMillisButton;
    int currentButtonState = digitalRead(BUTTON_PIN);
    if (lastButtonState == HIGH && currentButtonState == LOW) {
      lifes--;
      score++;
    }
    lastButtonState = currentButtonState;
  }
  displayscreen();
}

void led() {
  if (lifes == 3) {
    digitalWrite(LED_GREEN_PIN, HIGH);
    digitalWrite(LED_YELLOW_PIN, LOW);
    digitalWrite(LED_RED_PIN, LOW);
  } else if (lifes == 2) {
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(LED_YELLOW_PIN, HIGH);
    digitalWrite(LED_RED_PIN, LOW);
  } else if (lifes == 1) {
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(LED_YELLOW_PIN, LOW);
    digitalWrite(LED_RED_PIN, HIGH);
  } else if (lifes == 0) {
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(LED_YELLOW_PIN, LOW);
    digitalWrite(LED_RED_PIN, LOW);
  }
}

void joystick() {
  unsigned long currentMillisCount = millis();

  if (currentMillisCount - previousMillisCount >= countCooldown) {
    previousMillisCount = currentMillisCount;
    xValue = analogRead(ANALOG_PIN_JOYSTICK_X);
    yValue = analogRead(ANALOG_PIN_JOYSTICK_Y);
  }

  if (xValue < 200) {
    arrowUp();
  } else if (xValue > 800) {
    arrowDown();
  } else if (yValue < 200) {
    arrowRight();
  } else if (yValue > 800) {
    arrowLeft();
  } else {
    neutral();
  }
}

void neutral() {
  display.fillRect(56, 24, 16, 16, SH110X_WHITE);
}

void arrowUp() {
  display.fillRect(60, 30, 9, 16, SH110X_WHITE);
  display.fillTriangle(54, 30, 64, 20, 74, 30, SH110X_WHITE);
}

void arrowDown() {
  display.fillRect(60, 30, 9, 16, SH110X_WHITE);
  display.fillTriangle(54, 46, 64, 56, 74, 46, SH110X_WHITE);
}

void arrowLeft() {
  display.fillRect(48, 30, 16, 9, SH110X_WHITE);
  display.fillTriangle(64, 44, 74, 34, 64, 24, SH110X_WHITE);
}

void arrowRight() {
  display.fillRect(56, 30, 16, 9, SH110X_WHITE);
  display.fillTriangle(56, 44, 46, 34, 56, 24, SH110X_WHITE);
}

void potentiometer() {
  unsigned long currentMillisPot = millis();

  if (currentMillisPot - previousMillisPot >= potCooldown) {
    previousMillisPot = currentMillisPot;
    potValue = analogRead(ANALOG_PIN_POTENTIOMETER);
  }
  if (potValue < 150) {
    potValueRounded = 1;
  } else if (potValue < 250) {
    potValueRounded = 2;
  } else if (potValue < 350) {
    potValueRounded = 3;
  } else if (potValue < 450) {
    potValueRounded = 4;
  } else if (potValue < 550) {
    potValueRounded = 5;
  } else if (potValue < 650) {
    potValueRounded = 6;
  } else if (potValue < 750) {
    potValueRounded = 7;
  } else if (potValue < 850) {
    potValueRounded = 8;
  } else if (potValue < 950) {
    potValueRounded = 9;
  } else if (potValue < 1050) {
    potValueRounded = 10;
  }
}

void motor(bool dir) {
  if (lifes < 3) {
    
    if (dir) {
      switch (step_number) {
        case 0:
          digitalWrite(STEPPER_PIN_1, HIGH);
          digitalWrite(STEPPER_PIN_2, LOW);
          digitalWrite(STEPPER_PIN_3, LOW);
          digitalWrite(STEPPER_PIN_4, LOW);
          break;
        case 1:
          digitalWrite(STEPPER_PIN_1, LOW);
          digitalWrite(STEPPER_PIN_2, HIGH);
          digitalWrite(STEPPER_PIN_3, LOW);
          digitalWrite(STEPPER_PIN_4, LOW);
          break;
        case 2:
          digitalWrite(STEPPER_PIN_1, LOW);
          digitalWrite(STEPPER_PIN_2, LOW);
          digitalWrite(STEPPER_PIN_3, HIGH);
          digitalWrite(STEPPER_PIN_4, LOW);
          break;
        case 3:
          digitalWrite(STEPPER_PIN_1, LOW);
          digitalWrite(STEPPER_PIN_2, LOW);
          digitalWrite(STEPPER_PIN_3, LOW);
          digitalWrite(STEPPER_PIN_4, HIGH);
          break;
      }
    } else {
      switch (step_number) {
        case 0:
          digitalWrite(STEPPER_PIN_1, LOW);
          digitalWrite(STEPPER_PIN_2, LOW);
          digitalWrite(STEPPER_PIN_3, LOW);
          digitalWrite(STEPPER_PIN_4, HIGH);
          break;
        case 1:
          digitalWrite(STEPPER_PIN_1, LOW);
          digitalWrite(STEPPER_PIN_2, LOW);
          digitalWrite(STEPPER_PIN_3, HIGH);
          digitalWrite(STEPPER_PIN_4, LOW);
          break;
        case 2:
          digitalWrite(STEPPER_PIN_1, LOW);
          digitalWrite(STEPPER_PIN_2, HIGH);
          digitalWrite(STEPPER_PIN_3, LOW);
          digitalWrite(STEPPER_PIN_4, LOW);
          break;
        case 3:
          digitalWrite(STEPPER_PIN_1, HIGH);
          digitalWrite(STEPPER_PIN_2, LOW);
          digitalWrite(STEPPER_PIN_3, LOW);
          digitalWrite(STEPPER_PIN_4, LOW);
      }
    }
    step_number++;
    if (step_number > 3) {
      step_number = 0;
    }
  }
  if (lifes == 1) {
    motorSpeed = 2;
  }
}

void count() {
  if (lifes < 0) {
    lifes = 0;
  }

  if (lifes > 3) {
    lifes = 3;
  }

  if (score < 0) {
    score = 0;
  }

  if (score > 99) {
    score = 99;
  }

  if (lifes == 0) {
    display.clearDisplay();

    display.setCursor(60, 45);
    display.println(score);

    display.setCursor(42, 28);
    display.println("GAME OVER");

    display.display();
    delay(999999999);
  }
}