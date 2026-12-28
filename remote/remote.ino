// ESP32 30-pin (CH340 Type-C). Library: RF24
#include <SPI.h>
#include <RF24.h>

// ESP32 VSPI pins for NRF24L01+: SCK=18, MISO=19, MOSI=23
RF24 radio(4, 5);   // CE = GPIO4, CSN = GPIO5

// ADC1 input-only pins for joystick (3.3V max, no multiplexing needed!)
const int JOY_T = 34;       // Throttle axis (VRy)
const int JOY_S = 35;       // Steering axis (VRx)
const int BTN_HORN  = 25;   // Active HIGH button (with internal pulldown)
const int BTN_LIGHT = 26;   // Active LOW button  (with internal pullup)

struct Packet { int8_t t, s; uint8_t flags, seq; } pkt = {0, 0, 0, 0};
int midT, midS;
bool light = false, lastBtn = HIGH;

int8_t scale(int v, int mid) {
  int p = constrain((v - mid) * 105L / max(mid, 1), -100, 100);
  return abs(p) < 12 ? 0 : p;
}

void setup() {
  pinMode(BTN_HORN, INPUT_PULLDOWN);
  pinMode(BTN_LIGHT, INPUT_PULLUP);
  delay(200);
  midT = analogRead(JOY_T);
  midS = analogRead(JOY_S);   // keep sticks centred at power on

  radio.begin();
  radio.setChannel(80);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_HIGH);
  radio.setPayloadSize(sizeof(Packet));
  radio.setRetries(3, 3);
  radio.openWritingPipe((const uint8_t*)"CAR01");
  radio.stopListening();
}

void loop() {
  pkt.t = scale(analogRead(JOY_T), midT);   // if a direction is reversed, add a minus
  pkt.s = scale(analogRead(JOY_S), midS);
  bool b = digitalRead(BTN_LIGHT);
  if (lastBtn == HIGH && b == LOW) light = !light;
  lastBtn = b;
  pkt.flags = (digitalRead(BTN_HORN) ? 1 : 0) | (light ? 2 : 0);
  pkt.seq++;
  radio.write(&pkt, sizeof(pkt));
  delay(20);
}
