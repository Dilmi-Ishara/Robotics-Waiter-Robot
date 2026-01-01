#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

SoftwareSerial BT(10, 11); 
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

String lines[4];
String currentLine = "";
int lineIndex = 0;

const int buttonOrder = 8;
const int buttonMove = 9;

int lastOrderState = HIGH;
int lastMoveState = HIGH;

void setup() {
  Serial.begin(9600);
  BT.begin(9600);
  lcd.begin(16, 4);
  lcdPrint("Waiting Order...");
  pinMode(buttonOrder, INPUT_PULLUP);
  pinMode(buttonMove, INPUT_PULLUP);
}

void loop() {
  handleButton(buttonOrder, &lastOrderState, "1", "Order Sent!", "Order Btn");
  handleButton(buttonMove, &lastMoveState, "MOVE", "Robot Moving...", "Move Btn");
  handleBluetooth();
}

// ---------- Functions -----------
void lcdPrint(String msg) {
  lcd.clear();
  lcd.print(msg);
}

void handleButton(int pin, int* lastState, String msgBT, String msgLCD, String debugMsg) {
  int state = digitalRead(pin);
  if (state == LOW && *lastState == HIGH) {
    BT.println(msgBT);
    Serial.println(debugMsg + " pressed");
    lcdPrint(msgLCD);
    delay(600);
    lcdPrint("Waiting Order...");
  }
  *lastState = state;
}

void handleBluetooth() {
  while (BT.available()) {
    char c = BT.read();
    if (c == '*') {
      resetLCD();
    } else if (c == '\n') {
      storeLine();
    } else {
      currentLine += c;
    }
  }
}

void resetLCD() {
  lineIndex = 0;
  currentLine = "";
  lcdPrint("Waiting Order...");
}

void storeLine() {
  if (lineIndex < 4) {
    lines[lineIndex++] = currentLine;
    currentLine = "";
    showLines();
  }
}

void showLines() {
  lcd.clear();
  for (int i = 0; i < lineIndex; i++) {
    lcd.setCursor(0, i);
    lcd.print(lines[i]);
  }
}
