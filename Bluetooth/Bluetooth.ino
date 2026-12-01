// DFRobot Romeo BLE: USB = Serial, onboard Bluetooth = Serial1

// Motor definitions
int E1 = 5;     // M1 Speed Control
int E2 = 6;     // M2 Speed Control
int M1 = 4;     // M1 Direction Control
int M2 = 7;     // M2 Direction Control

const unsigned long MOVE_TIME = 1000;  // ms each move command runs
unsigned long moveStart = 0;
bool moving = false;

void stopMotors(void) {
  analogWrite(E1, 0);
  digitalWrite(M1, LOW);
  analogWrite(E2, 0);
  digitalWrite(M2, LOW);
  moving = false;
}

const int E1_SCALE = 100;   // M1 channel
const int E2_SCALE = 100;   // M2 channel

void setSpeed(byte a, byte b) {
  analogWrite(E1, (int)a * E1_SCALE / 100);
  analogWrite(E2, (int)b * E2_SCALE / 100);
}

void advance(byte a, byte b) {
  setSpeed(a, b);
  digitalWrite(M1, HIGH);
  digitalWrite(M2, LOW);
}

void back_off(byte a, byte b) {
  setSpeed(a, b);
  digitalWrite(M1, LOW);
  digitalWrite(M2, HIGH);
}

void turn_L(byte a, byte b) {
  setSpeed(a, b);
  digitalWrite(M1, HIGH);
  digitalWrite(M2, HIGH);
}

void turn_R(byte a, byte b) {
  setSpeed(a, b);
  digitalWrite(M1, LOW);
  digitalWrite(M2, LOW);
}
void startMove() {
  moving = true;
  moveStart = millis();
}

void handleCommand(char val) {
  switch (val) {
    case 'w':
      Serial.println("going forward");
      advance(255, 255);
      startMove();
      break;
    case 's':
      Serial.println("going backward");
      back_off(255, 255);
      startMove();
      break;
    case 'a':
      Serial.println("turning left");
      turn_L(255, 255);
      startMove();
      break;
    case 'd':
      Serial.println("turning right");
      turn_R(255, 255);
      startMove();
      break;
    case 'x':
      Serial.println("stopping");
      stopMotors();
      break;
    case 'z':
      Serial.println("hello world!");
      //Serial1.println("hello world!");
      break;
    default:
      break;  // ignore newlines and unknown characters
  }
}

void setup(void) {
  for (int i = 4; i <= 7; i++) pinMode(i, OUTPUT);
  stopMotors();

  Serial.begin(115200);   // USB serial monitor
  //Serial.begin(115200);  // Onboard BLE (Romeo BLE default baud rate)
  Serial.println("Ready. w = forward, d = right, a = left, s = backward, x = stop, z = hello");
}

void loop(void) {
  // Read commands from the onboard Bluetooth (LightBlue)
  while (Serial.available()) {
    char val = Serial.read();
    handleCommand(tolower(val));
  }

  // Auto-stop after MOVE_TIME without blocking, so 'x' works instantly
  if (moving && millis() - moveStart >= MOVE_TIME) {
    stopMotors();
  }
}