// AEDR-8300 (CJMCU-83) counter with 4-digit 7-segment display (5461BS, common ANODE)
// Board: Arduino Pro Micro 5V/16MHz -> select "Arduino Leonardo" in the IDE
//
// ENCODER:  VCC->VCC, GND->GND, CA->pin 2, CB->pin 3
// RESET BUTTON (optional): pin A2 -> button -> GND   (also 'r' in Serial Monitor)
//
// DISPLAY 5461BS (pin 1 = bottom-left, decimal points facing you, pins down;
//                 1..6 bottom row left->right, 7..12 top row right->left)
//   Display pin : function : Pro Micro pin      (ALL WIRED DIRECTLY, NO RESISTORS)
//        11     :   A      :  4
//         7     :   B      :  5
//         4     :   C      :  6
//         2     :   D      :  7
//         1     :   E      :  8
//        10     :   F      :  9
//         5     :   G      : 10
//         3     :   DP     : 16
//        12     :  Digit 1 : 14
//         9     :  Digit 2 : 15
//         8     :  Digit 3 : A0
//         6     :  Digit 4 : A1
//
// Two modes, chosen with DIGIT_RESISTORS below:
//
// DIGIT_RESISTORS 0 (no resistors at all): current limited by the ATmega's
//   internal pull-ups (~20-50 kOhm) -> ~0.1 mA per digit. Safe, but DIM.
//
// DIGIT_RESISTORS 1 (resistors on the 4 DIGIT wires only, segments direct):
//   Pro Micro 14 -> 10k || 10k (two 10k side by side = 5k) -> display 12 (digit 1)
//   Pro Micro 15 -> 220 ohm                                -> display 9  (digit 2)
//   Pro Micro A0 -> 1k                                     -> display 8  (digit 3)
//   Pro Micro A1 -> 1k                                     -> display 6  (digit 4)
//   Digit pins are driven HIGH here: NEVER use mode 1 without those resistors!
//   Digit 2 (220 ohm) gets a shorter on-time so it matches the 1k digits.
//   Digit 1 (5k) is dimmer; it is the thousands digit, the least important.
#define DIGIT_RESISTORS 1
// on-time per digit in microseconds (slot = 2000 us), used in mode 1
const unsigned int DUTY_US[4] = {2000, 450, 2000, 2000};
//
// Shows |count| (0..9999). The DP of the last digit lights when count is negative.

const uint8_t PIN_A = 2;   // PD1
const uint8_t PIN_B = 3;   // PD0
const uint8_t PIN_BTN = A2;

const uint8_t SEG_PINS[8] = {4, 5, 6, 7, 8, 9, 10, 16};   // A B C D E F G DP
const uint8_t DIG_PINS[4] = {14, 15, A0, A1};              // digit 1 (left) .. 4 (right)

// bit0=A ... bit6=G, bit7=DP
const uint8_t FONT[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};

volatile long          count  = 0;
volatile unsigned long edges  = 0;
volatile unsigned long errors = 0;
volatile uint8_t       prevState = 0;

const int8_t QDEC[16] = { 0,-1, 1, 0,  1, 0, 0,-1,  -1, 0, 0, 1,  0, 1,-1, 0 };

uint8_t digitBuf[4] = {0, 0, 0, FONT[0]};

static inline uint8_t readAB() {
  uint8_t p = PIND;
  return (((p >> 1) & 1) << 1) | (p & 1);   // A = PD1, B = PD0
}

void onEdge() {
  uint8_t cur = readAB();
  if (cur == prevState) return;
  if ((cur ^ prevState) == 3) {
    errors++;
  } else {
    count += QDEC[(prevState << 2) | cur];
    edges++;
  }
  prevState = cur;
}

bool serialOpen = false;

void resetCounters() {
  noInterrupts();
  count = 0; edges = 0; errors = 0;
  prevState = readAB();
  interrupts();
  if (serialOpen) Serial.println(F("--- reset ---"));
}

void setDisplay(long value) {
  bool neg = value < 0;
  unsigned long v = (unsigned long)(neg ? -value : value) % 10000UL;
  for (int i = 3; i >= 0; i--) {
    bool leadingBlank = (v == 0 && i < 3);
    digitBuf[i] = leadingBlank ? 0 : FONT[v % 10];
    v /= 10;
  }
  if (neg) digitBuf[3] |= 0x80;   
}

void refreshDisplay() {
  static uint8_t d = 0;
  static unsigned long t = 0;
  static bool on = false;
#if DIGIT_RESISTORS
  if (on && micros() - t >= DUTY_US[d]) {      
    pinMode(DIG_PINS[d], INPUT);
    on = false;
  }
#endif
  if (micros() - t < 2000) return;
  t = micros();
  pinMode(DIG_PINS[d], INPUT);                 
  for (uint8_t k = 0; k < 4; k++) {             
    d = (d + 1) & 3;
    if (digitBuf[d]) break;
  }
  uint8_t pat = digitBuf[d];
  for (uint8_t i = 0; i < 8; i++) {
    if ((pat >> i) & 1) {                     
      digitalWrite(SEG_PINS[i], LOW);
      pinMode(SEG_PINS[i], OUTPUT);
    } else {                                   
      pinMode(SEG_PINS[i], INPUT);
    }
  }
#if DIGIT_RESISTORS
  digitalWrite(DIG_PINS[d], HIGH);             
  pinMode(DIG_PINS[d], OUTPUT);
#else
  pinMode(DIG_PINS[d], INPUT_PULLUP);          
#endif
  on = true;
}

void setup() {
  for (uint8_t i = 0; i < 8; i++) { digitalWrite(SEG_PINS[i], LOW); pinMode(SEG_PINS[i], INPUT); }
  for (uint8_t i = 0; i < 4; i++) { pinMode(DIG_PINS[i], INPUT); }
  pinMode(PIN_A, INPUT);
  pinMode(PIN_B, INPUT);
  pinMode(PIN_BTN, INPUT_PULLUP);

  Serial.begin(115200);
  unsigned long t0 = millis();
  while (!Serial && millis() - t0 < 2000) { } 

  serialOpen = (bool)Serial;
  if (serialOpen) {
    Serial.print(F("[button] at start-up A2 reads "));
    Serial.println(digitalRead(PIN_BTN) ? F("HIGH (released - OK)") : F("LOW (pressed or shorted to GND!)"));
  }

  attachInterrupt(digitalPinToInterrupt(PIN_A), onEdge, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_B), onEdge, CHANGE);
  runSelfTest();
  resetCounters();
}

void runSelfTest() {
  if (serialOpen) Serial.println(F("--- display self-test: 8.8.8.8. then 1234 ---"));
  unsigned long ts = millis();
  for (uint8_t i = 0; i < 4; i++) digitBuf[i] = 0xFF;
  while (millis() - ts < 1500) refreshDisplay();
  for (uint8_t i = 0; i < 4; i++) digitBuf[i] = FONT[i + 1];
  while (millis() - ts < 3500) refreshDisplay();
}

void loop() {
  refreshDisplay();

  static unsigned long serialChk = 0;
  if (millis() - serialChk > 500) {            
    serialChk = millis();
    serialOpen = (bool)Serial;
  }

  if (serialOpen && Serial.available()) {
    char c = Serial.read();
    if (c == 'r' || c == 'R') resetCounters();
    if (c == 't' || c == 'T') runSelfTest();
  }

  static unsigned long pressedAt = 0;
  static bool pressed = false;
  bool down = digitalRead(PIN_BTN) == LOW;
  if (down && !pressed) {
    pressed = true;
    pressedAt = millis();
    if (serialOpen) Serial.println(F("[button] DOWN (A2 = LOW)"));
  } else if (!down && pressed) {
    pressed = false;
    if (serialOpen) Serial.println(F("[button] UP"));
    unsigned long held = millis() - pressedAt;
    if (held >= 1000) runSelfTest();
    else if (held >= 30) resetCounters();      
  }

  static unsigned long lastUpd = 0, lastEdges = 0, lastErrors = 0;
  if (millis() - lastUpd > 50) {
    lastUpd = millis();
    noInterrupts();
    long c = count; unsigned long e = edges, err = errors; uint8_t s = prevState;
    interrupts();
    setDisplay(c);
    if (serialOpen && (e != lastEdges || err != lastErrors)) {
      Serial.print(F("count="));    Serial.print(c);
      Serial.print(F("  edges="));  Serial.print(e);
      Serial.print(F("  errors=")); Serial.print(err);
      Serial.print(F("  A="));      Serial.print((s >> 1) & 1);
      Serial.print(F(" B="));       Serial.println(s & 1);
      lastEdges = e; lastErrors = err;
    }
  }
}
