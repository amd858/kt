#include "ACS712.h"
#include <EEPROM.h>

ACS712 sensor(ACS712_30A, A3);

#include <LCD_I2C.h>

LCD_I2C lcd(0x3F, 16, 2);

#define BULB_1 2
#define BULB_2 3
#define BULB_3 4
#define BULB_4 5
#define BUTTON_1 11
#define BUTTON_2 12

const int bufferSize = 100;  // Adjust the buffer size as needed
byte buffer1[bufferSize];
int writeIndex = 0;


float I = 0;
int last_bulb = 5;
int array_index = 0;
void bulb_on_off() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(i + 2, !digitalRead(i + 2));
  }
}



void peak_hours() {
  static bool togle = HIGH;
  if (togle) {
    digitalWrite(BULB_3, HIGH);
    digitalWrite(BULB_4, HIGH);
    lcd.setCursor(3, 1);
    lcd.print("Peak Hours");
    togle = LOW;
  } else {
    togle = HIGH;
    digitalWrite(BULB_1, LOW);
    digitalWrite(BULB_2, LOW);
    digitalWrite(BULB_3, LOW);
    digitalWrite(BULB_4, LOW);
    lcd.setCursor(3, 1);
    lcd.print("OFF PEAK   ");
  }

}
void setup() {

  pinMode(BULB_1, OUTPUT);
  pinMode(BULB_2, OUTPUT);
  pinMode(BULB_3, OUTPUT);
  pinMode(BULB_4, OUTPUT);

  pinMode(13, OUTPUT);

  digitalWrite(BULB_1, HIGH);
  digitalWrite(BULB_2, HIGH);
  digitalWrite(BULB_3, HIGH);
  digitalWrite(BULB_4, HIGH);

  pinMode(BUTTON_1, INPUT_PULLUP);
  pinMode(BUTTON_2, INPUT_PULLUP);

  Serial.begin(115200);
  sensor.calibrate();
  Serial.println("Done!");
  lcd.begin();
  lcd.backlight();
  bulb_on_off();
  lcd.setCursor(3, 1);
  lcd.print("OFF PEAK   ");


//  EEPROM.write(1, 0);
  writeIndex = EEPROM.read(400);
  
 int temp = writeIndex ;
  for (int i = 1; i < 101; i++)
  {
    temp = (temp + 1) % 100;
    float reading_float = EEPROM.read(temp);
    Serial.println(reading_float/100);
    delay(10);
    Serial.println(reading_float/100);
    
  }
}

void loop() {
  static unsigned long loopPreviousMillis = 0;
  static unsigned long previousMillis1 = 0;

  if (millis() - loopPreviousMillis >= 600) {

    I = sensor.getCurrentDC();
    if (I < 0.09) {
      I = 0;
    }

    lcd.setCursor(0, 0);
    lcd.print("I=" + String(I));
    lcd.setCursor(8, 0);
    lcd.print("t=" + String(millis() / 1000));
    I = I*100;
//    Serial.println(I);
    loopPreviousMillis = millis();
  }

  if (millis() - previousMillis1 >= 15000) {

        peak_hours();
        byte cruent = I;
    EEPROM.write(writeIndex,cruent);
//    Serial.print(writeIndex);
    
//    Serial.print(" = ");
    
    Serial.println(cruent);
    writeIndex = (writeIndex + 1) % bufferSize;
    EEPROM.write(400,writeIndex);
    
    previousMillis1 = millis();

  }
}
