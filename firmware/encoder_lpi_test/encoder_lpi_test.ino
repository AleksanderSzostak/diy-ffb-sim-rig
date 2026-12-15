const uint8_t PIN_A = 2;   // PD1
const uint8_t PIN_B = 3;   // PD0

volatile long          count  = 0;
volatile unsigned long edges  = 0;
volatile unsigned long errors = 0;
volatile uint8_t       prevState = 0;

const int8_t QDEC[16] = { 0,-1, 1, 0,  1, 0, 0,-1,  -1, 0, 0, 1,  0, 1,-1, 0 };

static inline uint8_t readAB() {
  uint8_t p = PIND;                       
  return (((p >> 1) & 1) << 1) | (p & 1); // A = PD1, B = PD0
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

void resetCounters() {
  noInterrupts();
  count = 0; edges = 0; errors = 0;
  prevState = readAB();
  interrupts();
  Serial.println(F("--- reset: slide across one full strip ---"));
}

void setup() {
  Serial.begin(115200);
  while (!Serial) { }                    
  pinMode(PIN_A, INPUT);
  pinMode(PIN_B, INPUT);
  attachInterrupt(digitalPinToInterrupt(PIN_A), onEdge, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_B), onEdge, CHANGE);
  Serial.println(F("AEDR-8300 LPI test. Expected counts per 50 mm strip:"));
  Serial.println(F("  75 LPI -> 592   150 LPI -> 1180   180 LPI -> 1416   212 LPI -> 1668"));
  resetCounters();
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'r' || c == 'R') resetCounters();
  }

  static unsigned long lastEdges = 0, lastErrors = 0;
  static unsigned long lastPrint = 0, lastBeat = 0;
  if (millis() - lastPrint > 250) {
    lastPrint = millis();
    noInterrupts();
    long c = count; unsigned long e = edges, err = errors; uint8_t s = prevState;
    interrupts();
    bool beat = millis() - lastBeat > 2000;  
    if (e != lastEdges || err != lastErrors || beat) {
      lastBeat = millis();
      if (beat && e == lastEdges && err == lastErrors) Serial.print(F("[idle] "));
      Serial.print(F("count="));    Serial.print(c);
      Serial.print(F("  |count|=")); Serial.print(labs(c));
      Serial.print(F("  edges="));  Serial.print(e);
      Serial.print(F("  errors=")); Serial.print(err);
      Serial.print(F("  A="));      Serial.print((s >> 1) & 1);
      Serial.print(F(" B="));       Serial.println(s & 1);
      lastEdges = e; lastErrors = err;
    }
  }
}
