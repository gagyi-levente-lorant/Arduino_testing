#include <Arduino.h>
#include "SevSeg.h"
SevSeg sevseg; 
#include <U8g2lib.h>

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
#ifdef U8X8_HAVE_HW_I2C
#include <Wire.h>
#endif

U8G2_MAX7219_8X8_1_4W_SW_SPI u8g2(U8G2_R1, /* clock=*/ 11, /* data=*/ 12, /* cs=*/ 10, U8X8_PIN_NONE);

const int buttonPin = 2;
int buttonState = 0;


//Rotary sensor code
int clkPin = 3;
int dtPin = 4;
int switchPin = 12;

int count = 0;
int clkPinLast = LOW;
int clkPinCurrent = LOW;

int xPin = A0;
int yPin = A1;
int joystickButtonPin = 13;

bool shooting = false;
int movingX = 0;
int movingY = 0;

int matrixDisplayX = 1;
int matrixDisplayY = 1;
char* matrixDisplayChar = "o";

int targetX = random(1,6);
int targetY = random(1,6);

boolean targetHit = false;

int currentContrast = 0;

// short currentSegmentedNumber = 0;

String emotionStr = "neutral"; // receives "happy"/"sad"/"neutral" from serial

// Prompt system
int loopCounter = 0;
int promptInterval = 15000; 
bool waitingForResponse = false;
String prompts[] = {"make happy", "make sad", "make number"};
int currentPromptIndex = 0;


void segmentedDisplaySetup(){
  byte numDigits = 1;
  byte digitPins[] = {};
  byte segmentPins[] = {5, 6, 7, 8, 9, 10, 11}; // a b c d e f g

  sevseg.begin(COMMON_CATHODE, numDigits, digitPins, segmentPins, true);
  sevseg.setBrightness(90);
}


void setup() {

  // segmentedDisplaySetup();

  pinMode(clkPin, INPUT);
  pinMode(dtPin, INPUT);

  Serial.begin(9600);

  while(!Serial){}


  Serial.println("Hello world");

  pinMode(xPin, INPUT);
  pinMode(yPin, INPUT);
  pinMode(joystickButtonPin, INPUT_PULLUP);


  u8g2.begin();
  u8g2.enableUTF8Print();		

}

void loop() {

  // Increment loop counter and check if we should send a prompt
  if (!waitingForResponse)
    loopCounter++;
  if (loopCounter >= promptInterval && !waitingForResponse) {
    // Send a random prompt
    currentPromptIndex = random(0, 3);
    Serial.println(prompts[currentPromptIndex]);
    waitingForResponse = true;
    loopCounter = 0;
    promptInterval = random(15000, 21000); // next interval: 15-20 loops
  }

  // Read incoming serial lines
  if (Serial.available()) {
    String s = Serial.readStringUntil('\n');
    s.trim();
    if (s.length() > 0) {
      // Check for "correct" response to reset waiting state
      if (s == "correct") {
        waitingForResponse = false;
        loopCounter = 0;
        Serial.println("OK");
      }
      // Check for emotion responses (still accept while waiting)
      else if (s == "happy" || s == "sad" || s == "neutral") {
        emotionStr = s;
        // Serial.print("Emotion set: ");
        // Serial.println(emotionStr);
      }
    }
  }

    u8g2.firstPage();
    do {

      u8g2.setContrast(currentContrast);
      
      // If waiting for a response, show a left arrow
      if (waitingForResponse) {
        // Draw left arrow
        u8g2.drawPixel(3, 2);
        u8g2.drawPixel(4, 3);
        u8g2.drawPixel(5, 4);
        u8g2.drawPixel(4, 4);
        u8g2.drawPixel(3, 4);
        u8g2.drawPixel(2, 4);
        u8g2.drawPixel(1, 4);
        u8g2.drawPixel(4, 5);
        u8g2.drawPixel(3, 6);
      }
      // If we received an emotion over serial, show a face instead of the game
      else if (emotionStr == "happy") {
        // eyes
        u8g2.drawPixel(2, 2);
        u8g2.drawPixel(5, 2);
        // smile
        u8g2.drawPixel(2, 5);
        u8g2.drawPixel(3, 6);
        u8g2.drawPixel(4, 6);
        u8g2.drawPixel(5, 5);
      }
      else if (emotionStr == "sad") {
        // eyes
        u8g2.drawPixel(2, 2);
        u8g2.drawPixel(5, 2);
        // frown
        u8g2.drawPixel(2, 5);
        u8g2.drawPixel(3, 4);
        u8g2.drawPixel(4, 4);
        u8g2.drawPixel(5, 5);
      }
      else {
        if (targetHit == true && shooting == false){
          targetX = random(1,6);
          targetY = random(1,6);
          targetHit = false;
          Serial.println("pew");
        }

        if (targetHit == false){
          u8g2.drawPixel(targetX, targetY);
        }

        if (matrixDisplayChar == "o"){
          u8g2.drawPixel(matrixDisplayX - 1, matrixDisplayY - 1);
          u8g2.drawPixel(matrixDisplayX, matrixDisplayY - 1);
          u8g2.drawPixel(matrixDisplayX + 1, matrixDisplayY - 1);
          u8g2.drawPixel(matrixDisplayX - 1, matrixDisplayY);
          u8g2.drawPixel(matrixDisplayX + 1, matrixDisplayY);
          u8g2.drawPixel(matrixDisplayX - 1, matrixDisplayY + 1);
          u8g2.drawPixel(matrixDisplayX, matrixDisplayY + 1);
          u8g2.drawPixel(matrixDisplayX + 1, matrixDisplayY + 1);
        }
        else if (matrixDisplayChar == "x"){
          u8g2.drawLine(matrixDisplayX-1, matrixDisplayY-1, matrixDisplayX+1, matrixDisplayY+1);
          u8g2.drawLine(matrixDisplayX-1, matrixDisplayY+1, matrixDisplayX+1, matrixDisplayY-1);

          if (targetX == matrixDisplayX && targetY == matrixDisplayY){
            targetHit = true;
            u8g2.drawPixel(targetX - 2, targetY);
            u8g2.drawPixel(targetX + 2, targetY);
            u8g2.drawPixel(targetX, targetY - 2);
            u8g2.drawPixel(targetX, targetY + 2);

          }

        }
      }
    } while ( u8g2.nextPage() );
  


  // sevseg.refreshDisplay();   

  int xValue = analogRead(xPin);
  int yValue = analogRead(yPin);
  int joystickButtonState = digitalRead(joystickButtonPin);


  if (joystickButtonState == LOW && !shooting){
    Serial.println("Jump");
    matrixDisplayChar = "x";
    shooting = true;
  }
  else if (joystickButtonState == HIGH && shooting){
    matrixDisplayChar = "o";
    shooting = false;
  }

  if (!movingY){
    if (xValue < 400){
      Serial.println("Up");
      matrixDisplayY = max(matrixDisplayY - 1, 1); // min y to keep dot visible
      movingY = 100;
    }
    else if (xValue > 600){
      Serial.println("Down");
      matrixDisplayY = min(matrixDisplayY + 1, 6); // 8 rows total, max index 6
      movingY = 100;
    }
  }
  else{
    if (xValue >= 400 && xValue <= 600){
      movingY = false;
    }
    else{
      if (movingY > 0)
        movingY -= 1;
    }
  }

  if (!movingX){
    if (yValue < 400){
      Serial.println("Right");
      matrixDisplayX = min(matrixDisplayX + 1, 6); // 8 columns total, max index 6
      movingX = 100;
    }
    else if (yValue > 600){
      Serial.println("Left");
      matrixDisplayX = max(matrixDisplayX - 1, 1);
      movingX = 100;
    }
  }
  else{
    if (yValue >= 400 && yValue <= 600){
      movingX = false;
    }
    else{
      if(movingX > 0)
        movingX -= 1;
    }
  }


  // if(Serial.available()){
  //   char c = Serial.read();
  //   buttonState = digitalRead(buttonPin);
  //   if(buttonState == HIGH){
  //     Serial.println(char(c - 32));
  //   }
  //   else{
  //     Serial.println(c);
  //   }
  // }

  clkPinCurrent = digitalRead(clkPin);

  if (clkPinLast == LOW && clkPinCurrent == HIGH){
    if (digitalRead(dtPin) == HIGH){
      if (count > 0){
        count = 0;
      }
      else count = -1;
    }
    else if(count < 0){
      count = 0;
    }
    else count = 1;

    currentContrast -= count * 15;

    currentContrast = max(0, (currentContrast % 256));

    // currentSegmentedNumber -= count;
    // if (currentSegmentedNumber < 0){
    //   currentSegmentedNumber = 9;
    // }
    // else if (currentSegmentedNumber > 9){
    //   currentSegmentedNumber = 0;
    // }

    // sevseg.setNumber(currentSegmentedNumber);
    
    Serial.println(currentContrast);
  }

  clkPinLast = clkPinCurrent;

}