bool right = true;


//input
int brakeBtn = 3;
int dirBtn = 2;
int stopBtn = 4;

unsigned long brakeStartTime   = 0;
unsigned long dirStartTime     = 0;
unsigned long stopStartTime    = 0;

const unsigned long BRAKE_DURATION_MS = 200;
const unsigned long DIR_DURATION_MS   = 200;
const unsigned long STOP_DURATION_MS  = 200;

bool isBraking    = false;
bool isChangingDir = false;
bool isStopping   = false;

//output
int speedPin = 6;
int dirPin = 7;
int brakePin = 8;
int stopPin = 9;


void setup() {
  pinMode(brakeBtn, INPUT);
  pinMode(dirBtn, INPUT);
  pinMode(stopBtn, INPUT);

  pinMode(speedPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(brakePin, OUTPUT);
  pinMode(stopPin, OUTPUT);


  Serial.begin(115200);
}

void loop() {
  unsigned long now = millis();

  bool brakePressed = (digitalRead(brakeBtn) == HIGH);
  bool dirPressed   = (digitalRead(dirBtn)   == HIGH);
  bool stopPressed  = (digitalRead(stopBtn)  == HIGH);

  if (brakePressed && !isBraking) {
    isBraking = true;
    brakeStartTime = now;
    Serial.println("BRAKE! (started)");
    digitalWrite(brakePin, HIGH);

  }

  if (isBraking && now - brakeStartTime >= BRAKE_DURATION_MS) {
    isBraking = false;
    digitalWrite(brakePin, LOW);
  }

  if (dirPressed && !isChangingDir) {
    isChangingDir = true;
    dirStartTime = now;
    right = !right;
    if(right){
      Serial.println("RIGHT!");
    }else{
      Serial.println("LEFT!");
      digitalWrite(dirPin, LOW);
    }
  }

  if (isChangingDir && now - dirStartTime >= DIR_DURATION_MS) {
    isChangingDir = false;
  }

  if (stopPressed && !isStopping) {
    isStopping = true;
    stopStartTime = now;
    Serial.println("STOP! (started)");
    digitalWrite(stopPin, LOW);
  }

  if (isStopping && now - stopStartTime >= STOP_DURATION_MS) {
    isStopping = false;
    digitalWrite(stopPin, HIGH);
  }

  //speed
   // 0   = 0% -> fully OFF
  // 128 = 50% 
  // 255 = 100% -> fully ON
  analogWrite(speedPin, 50);
}
