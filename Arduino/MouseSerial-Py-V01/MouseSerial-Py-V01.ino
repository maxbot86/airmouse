/*************************************************
 * ESP32 SERIAL MOUSE CONTROLLER
 * Joystick + HX710B (succión)
 *************************************************/

// ---------- PINES ----------
#define X_PIN     34
#define Y_PIN     35

#define HX_DATA   33
#define HX_CLK    25

// ---------- CONFIG ----------
#define SERIAL_BAUD 115200

#define DEAD_ZONE     8
#define SENSITIVITY  2

// HX710B thresholds (AJUSTAR!)
#define CLICK_ON   -6000
#define CLICK_OFF  -3000

// ---------- JOYSTICK RANGES ----------
int xMin = 4095, xMax = 0;
int yMin = 4095, yMax = 0;

// ---------- ESTADOS ----------
bool clicked = false;

// ---------- CALIBRACIÓN ----------
void calibrateJoystick() {
  Serial.println("CALIBRATING JOYSTICK...");
  unsigned long start = millis();

  while (millis() - start < 5000) {
    int x = analogRead(X_PIN);
    int y = analogRead(Y_PIN);

    xMin = min(xMin, x);
    xMax = max(xMax, x);
    yMin = min(yMin, y);
    yMax = max(yMax, y);

    delay(10);
  }

  Serial.print("XRANGE:");
  Serial.print(xMin);
  Serial.print(",");
  Serial.println(xMax);

  Serial.print("YRANGE:");
  Serial.print(yMin);
  Serial.print(",");
  Serial.println(yMax);

  Serial.println("READY");
}

// ---------- HX710B LECTURA ----------
long readHX710B() {
  while (digitalRead(HX_DATA));  // espera dato listo

  long value = 0;

  for (int i = 0; i < 24; i++) {
    digitalWrite(HX_CLK, HIGH);
    delayMicroseconds(1);
    value = (value << 1) | digitalRead(HX_DATA);
    digitalWrite(HX_CLK, LOW);
    delayMicroseconds(1);
  }

  // Pulso extra (ganancia default)
  digitalWrite(HX_CLK, HIGH);
  delayMicroseconds(1);
  digitalWrite(HX_CLK, LOW);

  // Sign extend 24 bits
  if (value & 0x800000) {
    value |= 0xFF000000;
  }

  return value;
}

// ---------- UTILIDADES ----------
int normalize(int v, int minV, int maxV) {
  int n = map(v, minV, maxV, -127, 127);
  return constrain(n, -127, 127);
}

void applyDeadZone(int &v) {
  if (abs(v) < DEAD_ZONE) v = 0;
}

int accelerate(int v) {
  int sign = (v >= 0) ? 1 : -1;
  v = abs(v);

  if (v < 10) return 0;
  if (v < 30) return sign * v;
  if (v < 60) return sign * (v * 1.5);
  return sign * (v * 2);
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(1000);

  Serial.println("ESP32 SERIAL MOUSE (HX710B)");

  pinMode(HX_CLK, OUTPUT);
  pinMode(HX_DATA, INPUT);
  digitalWrite(HX_CLK, LOW);

  calibrateJoystick();
}

// ---------- LOOP ----------
void loop() {
  // ---- Joystick ----
  int rawX = analogRead(X_PIN);
  int rawY = analogRead(Y_PIN);

  int mx = normalize(rawX, xMin, xMax);
  int my = normalize(rawY, yMin, yMax);

  applyDeadZone(mx);
  applyDeadZone(my);

  mx *= SENSITIVITY;
  my *= SENSITIVITY;

  mx = accelerate(mx);
  my = accelerate(my);

  // ---- Presión (HX710B) ----
  long pressure = readHX710B();

  // Histéresis para click por succión
  if (!clicked && pressure < CLICK_ON) {
    clicked = true;
  }

  if (clicked && pressure > CLICK_OFF) {
    clicked = false;
  }

  int click = clicked ? 1 : 0;

  // ---- Envío SERIAL ----
  Serial.print(mx);
  Serial.print(",");
  Serial.print(my);
  Serial.print(",");
  Serial.print(click);
  Serial.print(",");
  Serial.println(pressure);

  delay(15); // ~65 Hz
}
