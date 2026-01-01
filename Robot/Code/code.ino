// Motor pins
const int motorPins[2][2] = { {2,3}, {4,5} }; // {Fwd, Rev} for left and right
const int motorPWM[2] = {9, 10};              // ENA, ENB

// IR sensors
const int irPins[5] = {6, 7, 8, 11, 12}; // Left, MidLeft, Center, MidRight, Right

// Pushbuttons
const int buttonOrder = A0;
const int buttonMove = A1;

const int maxSpeed = 100;

void setup() {
  for(int i=0;i<2;i++){
    pinMode(motorPins[i][0], OUTPUT);
    pinMode(motorPins[i][1], OUTPUT);
    pinMode(motorPWM[i], OUTPUT);
  }
  for(int i=0;i<5;i++) pinMode(irPins[i], INPUT);
  pinMode(buttonOrder, INPUT_PULLUP);
  pinMode(buttonMove, INPUT_PULLUP);

  Serial.begin(9600);
}

void loop() {
  handleButtons();
  handleLineFollow();
}

// ---------- Pushbutton handlers ----------
void handleButtons(){
  if(digitalRead(buttonOrder) == LOW) operateOrderMotor();
  if(digitalRead(buttonMove) == LOW) operateTurnMotor();
}

void operateOrderMotor(){
  setMotors(100, 100, true, true);
  delay(15);
  stopMotors();
}

void operateTurnMotor(){
  setMotors(50, 100, false, true);
  delay(15);
  stopMotors();
}

// ---------- Line-following ----------
void handleLineFollow(){
  int sensor[5];
  for(int i=0;i<5;i++) sensor[i] = digitalRead(irPins[i]);

  if(sensor[2] == LOW) moveForward();
  else if(sensor[1] == LOW) turnSlightLeft();
  else if(sensor[3] == LOW) turnSlightRight();
  else if(sensor[0] == LOW) turnHardLeft();
  else if(sensor[4] == LOW) turnHardRight();
  else stopMotors();
}

// ---------- Motor control ----------
void setMotors(int leftSpeed, int rightSpeed, bool leftForward, bool rightForward){
  digitalWrite(motorPins[0][0], leftForward);
  digitalWrite(motorPins[0][1], !leftForward);
  digitalWrite(motorPins[1][0], rightForward);
  digitalWrite(motorPins[1][1], !rightForward);
  analogWrite(motorPWM[0], leftSpeed);
  analogWrite(motorPWM[1], rightSpeed);
}

void moveForward()        { setMotors(maxSpeed,maxSpeed,true,true); }
void turnSlightLeft()     { setMotors(maxSpeed/2,maxSpeed,false,true); }
void turnSlightRight()    { setMotors(maxSpeed,maxSpeed/2,true,false); }
void turnHardLeft()       { setMotors(maxSpeed,maxSpeed,false,true); }
void turnHardRight()      { setMotors(maxSpeed,maxSpeed,true,false); }
void stopMotors()         { setMotors(0,0,true,true); }
