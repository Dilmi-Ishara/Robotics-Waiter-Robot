
#include <Keypad.h>
#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

SoftwareSerial BT(10, 11); 
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

const int motorPinOrder = 8;
const int motorPinMove = 12;

const byte ROWS = 4, COLS = 3;
char keys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};
byte rowPins[ROWS] = {A0, A1, A2, A3};
byte colPins[COLS] = {A4, A5, 9};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String tableNo;
String foodItems[3];
int foodCount = 0;
bool tableSelected = false;
bool selectingFood = false;

// ---------- Setup ----------
void setup() {
  Serial.begin(9600);
  BT.begin(9600);
  lcd.begin(16, 2);
  pinMode(motorPinOrder, OUTPUT);
  pinMode(motorPinMove, OUTPUT);
  resetAll();
}

// ---------- Loop ----------
void loop() {
  handleBluetooth();
  handleKeypad();
}

// ---------- Functions ----------
void resetAll() {
  tableNo = "";
  foodCount = 0;
  tableSelected = false;
  selectingFood = false;
  lcd.clear();
  lcd.print("Table? 1 or 2");
}

String getFoodItem(char key) {
  String items[9] = {"Burger","Pizza","Noodles","Sandwich","FriedRice","Pasta","Salad","HotDog","IceCream"};
  if (key >= '1' && key <= '9') return items[key - '1'];
  return "";
}

void moveOrderMotor() {
  lcd.clear(); lcd.print("Moving Order...");
  digitalWrite(motorPinOrder, HIGH);
  delay(500);
  digitalWrite(motorPinOrder, LOW);
}

void moveForwardMotor() {
  lcd.clear(); lcd.print("Moving Forward...");
  digitalWrite(motorPinMove, HIGH);
  delay(500);
  digitalWrite(motorPinMove, LOW);
}

void handleBluetooth() {
  if (BT.available()) {
    String msg = BT.readStringUntil('\n');
    msg.trim();
    Serial.println("Received: " + msg);

    if (msg == "1") {
      lcd.clear(); lcd.print("Order Btn");
      lcd.setCursor(0, 1); lcd.print("Order Moving...");
      moveOrderMotor();
    } else if (msg == "MOVE") {
      lcd.clear(); lcd.print("Forward Btn");
      lcd.setCursor(0, 1); lcd.print("Moving Robo...");
      moveForwardMotor();
    }
  }
}

void handleKeypad() {
  char key = keypad.getKey();
  if (!key) return;

  if (!tableSelected && (key == '1' || key == '2')) {
    tableNo = (key == '1') ? "Table01" : "Table02";
    tableSelected = true;
    lcd.clear(); lcd.print("Selected: "); lcd.print(tableNo);
    delay(1000);
    lcd.clear(); lcd.print("Press 0 to add"); lcd.setCursor(0,1); lcd.print("food items");
  }
  else if (tableSelected && !selectingFood && key == '0') {
    selectingFood = true; foodCount = 0;
    lcd.clear(); lcd.print("Select Food:");
  }
  else if (key == '*') {
    BT.write('*'); resetAll();
  }
  else if (selectingFood && key >= '1' && key <= '9') {
    if (foodCount < 3) {
      foodItems[foodCount++] = getFoodItem(key);
      lcd.clear(); lcd.print("Added:"); lcd.setCursor(0,1); lcd.print(foodItems[foodCount-1]);
      delay(1000);
      lcd.clear(); lcd.print("Items: "); lcd.print(foodCount);
    } else {
      lcd.clear(); lcd.print("Max 3 items");
      delay(1000);
      lcd.clear(); lcd.print("Press # to Send");
    }
  }
  else if (key == '#' && selectingFood && foodCount > 0) {
    String message = tableNo + "\n";
    for (int i=0; i<foodCount; i++) message += foodItems[i] + "\n";
    BT.print(message);
    Serial.println("Sent:\n" + message);
    lcd.clear(); lcd.print("Order Sent!");
    delay(1500);
    moveOrderMotor();
    resetAll();
  }
}
