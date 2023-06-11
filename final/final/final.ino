#include "ACS712.h"
ACS712 sensor(ACS712_30A, A3);
//ACS712_20A for 20 Amp type
//ACS712_30A for 30 Amp type

#define BULB_1 2
#define BULB_2 3
#define BULB_3 4
#define BULB_4 5
#define BUTTON_1 11
#define BUTTON_2 12

float I = 0;
int last_bulb = 5;


void bulb_on_off() {

  static int counter = 2;

  digitalWrite(counter, !digitalRead(counter));

  Serial.println("counter=" + String(counter));
  counter++;
  if (counter > last_bulb) {
    counter = 2;
  }
}
void peak_hours() {
  static bool togle = HIGH;
  if (togle) {
    last_bulb = BULB_2;
    digitalWrite(BULB_3, HIGH);
    digitalWrite(BULB_4, HIGH);
    digitalWrite(13, HIGH);
    togle = LOW;
  } else {
    togle = HIGH;
    digitalWrite(13, LOW);
    last_bulb = BULB_4;

  }
}
void setup() {
  pinMode(BULB_1, OUTPUT);
  pinMode(BULB_2, OUTPUT);
  pinMode(BULB_3, OUTPUT);
  pinMode(BULB_4, OUTPUT);
  pinMode(13,OUTPUT);
  digitalWrite(BULB_1, HIGH);
  digitalWrite(BULB_2, HIGH);
  digitalWrite(BULB_3, HIGH);
  digitalWrite(BULB_4, HIGH);
  
  pinMode(BUTTON_1, INPUT_PULLUP);
  pinMode(BUTTON_2, INPUT_PULLUP);
  Serial.begin(115200);
  sensor.calibrate();
  Serial.println("Done!");
}

void loop() {
  static unsigned long loopPreviousMillis = 0;

  static unsigned long previousMillis1 = 0;
  static unsigned long previousMillis2 = 0;

  static bool button1LastState = HIGH;
  static bool button2LastState = HIGH;

  if (!digitalRead(BUTTON_1) && button1LastState) {

    if (millis() - previousMillis1 >= 1000) {
      button1LastState = LOW;
      previousMillis1 = millis();
      peak_hours();
    }
  } else if (digitalRead(BUTTON_1)) {
    button1LastState = HIGH;
  }
  if (!digitalRead(BUTTON_2) && button2LastState) {
    if (millis() - previousMillis2 >= 1000) {
      button2LastState = LOW;
      previousMillis2 = millis();
      bulb_on_off();
    }

  } else if (digitalRead(BUTTON_2)) {
    button2LastState = HIGH;
  }

  if (millis() - loopPreviousMillis >= 300) {

    I = sensor.getCurrentAC();
    //ignoring the value below 0.09
    if (I < 0.09) {
      I = 0;
    }
    I= I*220;
    Serial.println(I);
    loopPreviousMillis = millis();
  }
}
