// LOLIN(WEMOS) D1 mini V2 / NodeMCU (ESP8266).
// Libraries: RF24, WebSockets (Markus Sattler), ArduinoJson 7.
// Note: Designed for 4-pin motor control (DRV8833 or TB6612FNG with PWMA/PWMB/STBY tied HIGH).
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <RF24.h>
#include "app.h"

// SPI pins used automatically by NRF24L01+: SCK=D5(GPIO14), MISO=D6(GPIO12), MOSI=D7(GPIO13)
RF24 radio(D4, D8);   // CE = D4 (GPIO2), CSN = D8 (GPIO15)

// Motor driver pins (Left = A, Right = B)
const int AIN1 = D1;  // GPIO5
const int AIN2 = D2;  // GPIO4
const int BIN1 = D3;  // GPIO0
const int BIN2 = D0;  // GPIO16

// Optional lights/horn (using RX/TX; comment out Serial if used)
const int HEAD = 3;   // RX (GPIO3)
const int HORN = 1;   // TX (GPIO1)
const int BATT = A0;  // Analog input (ensure voltage divider keeps A0 <= 3.2V)

const int GEAR[3] = {100, 140, 180};   // 180 of 255 keeps 6V motors safe

ESP8266WebServer web(80);
WebSocketsServer ws(81);
struct Packet { int8_t t, s; uint8_t flags, seq; } rem = {0, 0, 0, 0};
struct { int t, b, s, g = 1, rev, low, dip, haz, horn; } app;
unsigned long remAt = 0, appAt = 0, sendAt = 0;
bool waitNeutral = false, everLinked = false, radioOk = false;

void motor(int in1, int in2, int v) {
  int spd = constrain(abs(v), 0, 255);
  if (v > 0) {
    analogWrite(in1, spd);
    analogWrite(in2, 0);
  } else if (v < 0) {
    analogWrite(in1, 0);
    analogWrite(in2, spd);
  } else {
    analogWrite(in1, 0);
    analogWrite(in2, 0);
  }
}

void brakeMotors() {
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, HIGH);
}

void drive(int base, int steer, int lim) {    // base -lim..lim, steer -100..100
  int inner = base - (long)base * abs(steer) * 15 / 1000;
  motor(AIN1, AIN2, constrain(steer < 0 ? inner : base, -lim, lim));  // left pair
  motor(BIN1, BIN2, constrain(steer > 0 ? inner : base, -lim, lim));  // right pair
}

void onWs(uint8_t n, WStype_t type, uint8_t *data, size_t len) {
  if (type != WStype_TEXT) return;
  JsonDocument d;
  if (deserializeJson(d, data, len)) return;
  app.t = d["t"]; app.b = d["b"]; app.s = d["s"]; app.g = constrain((int)d["g"], 1, 3);
  app.rev = d["rev"]; app.low = d["low"]; app.dip = d["dip"]; app.haz = d["haz"]; app.horn = d["horn"];
  appAt = millis();
  if (millis() - sendAt > 300) {
    sendAt = millis();
    // Adjust 3.2f / divider multiplier to match your actual battery voltage divider on A0
    float v = (analogRead(BATT) / 1023.0f) * 3.2f * 3.0f;
    JsonDocument r;
    r["nrf"] = remAt && millis() - remAt < 500;
    r["bat"] = constrain((int)((v - 6.4f) * 50), 0, 100);
    r["p"] = d["p"];
    String out;
    serializeJson(r, out);
    ws.sendTXT(n, out);
  }
}

void setup() {
  for (int p : {AIN1, AIN2, BIN1, BIN2, HEAD, HORN}) {
    pinMode(p, OUTPUT);
    digitalWrite(p, LOW);
  }
  analogWriteFreq(1000);
  analogWriteRange(255);

  radioOk = radio.begin();
  if (radioOk) {
    radio.setChannel(80);
    radio.setDataRate(RF24_250KBPS);
    radio.setPALevel(RF24_PA_HIGH);
    radio.setPayloadSize(sizeof(Packet));
    radio.openReadingPipe(1, (const uint8_t*)"CAR01");
    radio.startListening();
  }

  WiFi.softAP("SmartCar", "12345678", 1, 0, 4);   // change this password
  web.on("/", [] { web.send_P(200, "text/html", APP); });
  web.begin();
  ws.begin();
  ws.onEvent(onWs);
}

void loop() {
  web.handleClient();
  ws.loop();
  while (radioOk && radio.available()) {
    radio.read(&rem, sizeof(rem));
    remAt = millis();
  }
  unsigned long now = millis();
  bool useRem = remAt && now - remAt < 500;
  bool useApp = appAt && now - appAt < 500;
  if (useRem || useApp) everLinked = true;
  if (useRem) waitNeutral = true;
  else if (useApp && !app.t) waitNeutral = false;   // app must release pedal first

  bool braking = false;
  if (useRem) {
    int base = rem.t * GEAR[2] / 100, st = rem.s;
    if (base == 0 && st != 0) {                     // turn on the spot
      motor(AIN1, AIN2, st * GEAR[1] / 100);
      motor(BIN1, BIN2, -st * GEAR[1] / 100);
    } else {
      drive(base, st, GEAR[2]);
    }
  } else if (useApp && app.b) {
    brakeMotors();
    braking = true;
  } else if (useApp && app.t && !waitNeutral) {
    int g = GEAR[app.g - 1];
    drive(app.rev ? -g : g, app.s, g);
  } else {
    drive(0, 0, 0);
  }

  bool lost = everLinked && !useRem && !useApp;
  bool blink = (now / 400) % 2;
  bool hz = lost || (useApp && app.haz);
  bool low = (useApp && app.low) || (useRem && (rem.flags & 2));
  int head = (useApp && app.dip) ? 255 : (low ? 70 : 0);
  if (hz) head = blink ? 255 : 0;
  analogWrite(HEAD, head);
  digitalWrite(HORN, (useApp && app.horn) || (useRem && (rem.flags & 1)));
  delay(2);
}
