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
unsigned long previousMillisTimer = 0;
const long buttonCooldown = 50;
const long countCooldown = 100;
const long potCooldown = 100;
const long motorCooldown = 2;
const long timerCooldown = 100;

int lastButtonState = HIGH;

int potValue;
int potValueRounded;

int step_number = 0;

int xValue;
int yValue;

int motorSpeed = 5;

int lifes = 3;
int score = 0;
float time;
float timeLimit;
float timeMin = 5;
unsigned long startTime;

int buttonCount;
int buttonAmount;
int arrowDirection;
int currentDirection = 0;

int mathQuestion = 0;
int x;
int y;
char operand = '+';

int answer1;
int answer2;
int answer3;
int answer4;

int minigame;
bool newRound = true;

bool complete;

bool inMenu = true;
bool running = false;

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
}

void loop() {
  if (inMenu == true) {
    menu();
  }

  if (running == true) {
    game();
  }
}

void menu() {
  potentiometer();
  menubutton();
  displayscreenmenu();
}

void startRound() {
  randomSeed(analogRead(A2));
  minigame = random(1, 4);
  buttonAmount = random(2, 10);
  buttonCount = 0;

  arrowDirection = random(1, 5);

  mathQuestion = random(1, 5);
  x = random(1, 10);
  y = random(1, 10);
  if (x == y) {
    x = random(1, 10);
    y = random(1, 10);
  }
  mathquestions();

  complete = false;
  newRound = false;
}

void game() {

  if (newRound) {
    startRound();
  }

  button();
  led();
  timer();
  count();
  motor(false);
  delay(motorSpeed);
  displayscreen();
}

void displayscreenmenu() {

  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("Select difficulty");
  display.setCursor(55, 15);
  display.println(potValueRounded);

  display.display();
}

void menubutton() {
  unsigned long currentMillisButton = millis();

  if (currentMillisButton - previousMillisButton >= buttonCooldown) {
    previousMillisButton = currentMillisButton;
    int currentButtonState = digitalRead(BUTTON_PIN);
    if (lastButtonState == HIGH && currentButtonState == LOW) {
      inMenu = false;
      running = true;
    }
    lastButtonState = currentButtonState;
  }

  time = 10;
}

void displayscreen() {
  display.clearDisplay();

  layout();

  buttonvisual();

  joystick();

  pickminigame();

  display.display();
}

void layout() {
  display.setCursor(0, 0);
  display.println(lifes);

  display.setCursor(116, 0);
  display.println(score);

  display.setCursor(56, 0);
  display.println(time, 1);

  display.drawLine(64, 8, 64, 64, SH110X_WHITE);
  display.drawLine(0, 8, 128, 8, SH110X_WHITE);
}

void button() {
  unsigned long currentMillisButton = millis();

  if (currentMillisButton - previousMillisButton >= buttonCooldown) {
    previousMillisButton = currentMillisButton;
    int currentButtonState = digitalRead(BUTTON_PIN);
    if (lastButtonState == HIGH && currentButtonState == LOW) {
      if (minigame == 1) {
        buttonCount++;
      }
    }
    lastButtonState = currentButtonState;
  }
}

void buttonvisual() {
  if (lastButtonState == LOW) {
    display.fillRect(23, 25, 15, 5, SH110X_WHITE);
    display.drawRect(26, 23, 9, 2, SH110X_WHITE);
  }
  if (lastButtonState == HIGH) {
    display.fillRect(23, 25, 15, 5, SH110X_WHITE);
    display.drawRect(26, 20, 9, 5, SH110X_WHITE);
  }
  display.setCursor(10, 22);
  display.print(buttonCount);
}

void timer() {
  unsigned long currentMillisTimer = millis();

  float multiplier = 0.1 + (potValueRounded * 0.01);
  timeLimit = 10 - (score * multiplier);

  if (timeLimit < timeMin) {
    timeLimit = timeMin;
  }

  if (currentMillisTimer - previousMillisTimer >= timerCooldown) {
    previousMillisTimer = currentMillisTimer;
    time -= 0.1;
  }

  if (time > timeLimit) {
    time = timeLimit;
  }

  if (time <= 0.0) {

    if (buttonCount == buttonAmount && minigame == 1) {
      score++;
      complete = true;
    } else if (buttonCount != buttonAmount && minigame == 1) {
      lifes--;
      complete = false;
    }

    if (currentDirection == arrowDirection && currentDirection != 0 && minigame == 2) {
      score++;
      complete = true;
    } else if (currentDirection != arrowDirection && minigame == 2) {
      lifes--;
      complete = false;
    }

    if (currentDirection == mathQuestion && currentDirection != 0 && minigame == 3) {
      score++;
      complete = true;
    } else if (currentDirection != mathQuestion && minigame == 3) {
      lifes--;
      complete = false;
    }

    time = timeLimit;
    newRound = true;
  }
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
    currentDirection = 1;
    arrowUp();
  } else if (xValue > 800) {
    currentDirection = 2;
    arrowDown();
  } else if (yValue < 200) {
    currentDirection = 3;
    arrowLeft();
  } else if (yValue > 800) {
    currentDirection = 4;
    arrowRight();
  } else {
    currentDirection = 0;
    neutral();
  }
}

void buttonminigame() {

  display.setCursor(66, 9);
  display.print("press the");

  display.setCursor(66, 20);
  display.print("button");

  display.setCursor(88, 35);
  display.print(buttonAmount);

  display.setCursor(66, 50);
  display.print("times");
}

void arrowminigame() {

  if (arrowDirection == 1) {
    display.fillRect(92, 35, 9, 16, SH110X_WHITE);
    display.fillTriangle(89, 35, 103, 35, 96, 28, SH110X_WHITE);
  }

  if (arrowDirection == 2) {
    display.fillRect(92, 35, 9, 16, SH110X_WHITE);
    display.fillTriangle(89, 51, 103, 51, 96, 58, SH110X_WHITE);
  }

  if (arrowDirection == 3) {
    display.fillRect(89, 38, 16, 9, SH110X_WHITE);
    display.fillTriangle(89, 35, 89, 49, 82, 42, SH110X_WHITE);
  }

  if (arrowDirection == 4) {
    display.fillRect(89, 38, 16, 9, SH110X_WHITE);
    display.fillTriangle(105, 35, 105, 49, 112, 42, SH110X_WHITE);
  }
}

void mathminigame() {
  if (mathQuestion != 3) {
    display.setCursor(80, 12);
    display.print(x);
  } else {
    display.setCursor(80, 12);
    display.print(y);
  }

  display.setCursor(95, 12);
  display.print(operand);

  if (mathQuestion != 3) {
    display.setCursor(110, 12);
    display.print(y);
  } else {
    display.setCursor(110, 12);
    display.print(x);
  }

  display.setCursor(66, 23);
  display.print(answer1);
  display.fillTriangle(114, 31, 122, 31, 118, 23, SH110X_WHITE);

  display.setCursor(66, 33);
  display.print(answer2);
  display.fillTriangle(114, 33, 122, 33, 118, 41, SH110X_WHITE);

  display.setCursor(66, 44);
  display.print(answer3);
  display.fillTriangle(122, 44, 122, 52, 114, 48, SH110X_WHITE);

  display.setCursor(66, 55);
  display.print(answer4);
  display.fillTriangle(114, 55, 114, 63, 122, 59, SH110X_WHITE);
}

void mathquestions() {
  answer1 = x + y;
  answer2 = x - y;
  answer3 = y - x;
  answer4 = x * y;

  if (mathQuestion == 1) {
    operand = '+';
  } else if (mathQuestion == 2) {
    operand = '-';
  } else if (mathQuestion == 3) {
    operand = '-';
  } else if (mathQuestion == 4) {
    operand = '*';
  }
}

void pickminigame() {

  if (minigame == 1) {
    buttonminigame();
  }

  if (minigame == 2) {
    arrowminigame();
  }

  if (minigame == 3) {
    mathminigame();
  }
}

void neutral() {
  display.fillRect(23, 40, 16, 16, SH110X_WHITE);
}

void arrowUp() {
  display.fillRect(26, 40, 9, 16, SH110X_WHITE);
  display.fillTriangle(23, 40, 37, 40, 30, 33, SH110X_WHITE);
}

void arrowDown() {
  display.fillRect(26, 40, 9, 16, SH110X_WHITE);
  display.fillTriangle(23, 56, 37, 56, 30, 63, SH110X_WHITE);
}

void arrowLeft() {
  display.fillRect(23, 43, 16, 9, SH110X_WHITE);
  display.fillTriangle(23, 40, 23, 54, 16, 47, SH110X_WHITE);
}

void arrowRight() {
  display.fillRect(23, 43, 16, 9, SH110X_WHITE);
  display.fillTriangle(39, 40, 39, 54, 46, 47, SH110X_WHITE);
}

void potentiometer() {
  unsigned long currentMillisPot = millis();

  if (currentMillisPot - previousMillisPot >= potCooldown) {
    previousMillisPot = currentMillisPot;
    potValue = analogRead(ANALOG_PIN_POTENTIOMETER);
  }

  if (potValue < 50) {
    potValueRounded = 0;
    timeMin = 4;
  } else if (potValue < 150) {
    potValueRounded = 1;
    timeMin = 3.8;
  } else if (potValue < 250) {
    potValueRounded = 2;
    timeMin = 3.6;
  } else if (potValue < 350) {
    potValueRounded = 3;
    timeMin = 3.4;
  } else if (potValue < 450) {
    potValueRounded = 4;
    timeMin = 3.2;
  } else if (potValue < 550) {
    potValueRounded = 5;
    timeMin = 3;
  } else if (potValue < 650) {
    potValueRounded = 6;
    timeMin = 2.8;
  } else if (potValue < 750) {
    potValueRounded = 7;
    timeMin = 2.6;
  } else if (potValue < 850) {
    potValueRounded = 8;
    timeMin = 2.4;
  } else if (potValue < 950) {
    potValueRounded = 9;
    timeMin = 2.2;
  } else if (potValue < 1050) {
    potValueRounded = 10;
    timeMin = 2;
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