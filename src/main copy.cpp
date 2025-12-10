// #include <Arduino.h>
// #include "SevSeg.h"
// SevSeg sevseg; 
// #include <U8g2lib.h>

// #ifdef U8X8_HAVE_HW_SPI
// #include <SPI.h>
// #endif
// #ifdef U8X8_HAVE_HW_I2C
// #include <Wire.h>
// #endif

// U8G2_MAX7219_8X8_1_4W_SW_SPI u8g2(U8G2_R1, /* clock=*/ 11, /* data=*/ 12, /* cs=*/ 10, U8X8_PIN_NONE);

// const int buttonPin = 2;
// int buttonState = 0;


// //Rotary sensor code
// int clkPin = 3;
// int dtPin = 4;
// int switchPin = 12;

// int count = 0;
// int clkPinLast = LOW;
// int clkPinCurrent = LOW;

// int xPin = A0;
// int yPin = A1;
// int joystickButtonPin = 13;

// bool jumping = false;
// bool movingX = false;
// bool movingY = false;

// int matrixDisplayX = 1;
// int matrixDisplayY = 1;
// char* matrixDisplayChar = "o";

// int targetX = random(1,6);
// int targetY = random(1,6);

// boolean targetHit = false;

// int currentContrast = 0;

// // short currentSegmentedNumber = 0;


// void segmentedDisplaySetup(){
//   byte numDigits = 1;
//   byte digitPins[] = {};
//   byte segmentPins[] = {5, 6, 7, 8, 9, 10, 11}; // a b c d e f g

//   sevseg.begin(COMMON_CATHODE, numDigits, digitPins, segmentPins, true);
//   sevseg.setBrightness(90);
// }


// void setup() {

//   // segmentedDisplaySetup();

//   pinMode(clkPin, INPUT);
//   pinMode(dtPin, LOW);

//   Serial.begin(9600);

//   while(!Serial){}


//   Serial.println("Hello world");

//   pinMode(xPin, INPUT);
//   pinMode(yPin, INPUT);
//   pinMode(joystickButtonPin, INPUT_PULLUP);


//   u8g2.begin();
//   u8g2.enableUTF8Print();		

// }

// void loop() {

  
//     u8g2.firstPage();
//     do {

//       u8g2.setContrast(max(0, min(255, currentContrast)));

//       if (targetHit == true && jumping == false){
//         targetX = random(1,6);
//         targetY = random(1,6);
//         targetHit = false;
//       }

//       if (targetHit == false){
//         u8g2.drawPixel(targetX, targetY);
//       }

//       if (matrixDisplayChar == "o"){
//         u8g2.drawPixel(matrixDisplayX - 1, matrixDisplayY - 1);
//         u8g2.drawPixel(matrixDisplayX, matrixDisplayY - 1);
//         u8g2.drawPixel(matrixDisplayX + 1, matrixDisplayY - 1);
//         u8g2.drawPixel(matrixDisplayX - 1, matrixDisplayY);
//         u8g2.drawPixel(matrixDisplayX + 1, matrixDisplayY);
//         u8g2.drawPixel(matrixDisplayX - 1, matrixDisplayY + 1);
//         u8g2.drawPixel(matrixDisplayX, matrixDisplayY + 1);
//         u8g2.drawPixel(matrixDisplayX + 1, matrixDisplayY + 1);
//       }
//       else if (matrixDisplayChar == "x"){
//         u8g2.drawLine(matrixDisplayX-1, matrixDisplayY-1, matrixDisplayX+1, matrixDisplayY+1);
//         u8g2.drawLine(matrixDisplayX-1, matrixDisplayY+1, matrixDisplayX+1, matrixDisplayY-1);

//         if (targetX == matrixDisplayX && targetY == matrixDisplayY){
//           targetHit = true;
//           u8g2.drawPixel(targetX - 2, targetY);
//           u8g2.drawPixel(targetX + 2, targetY);
//           u8g2.drawPixel(targetX, targetY - 2);
//           u8g2.drawPixel(targetX, targetY + 2);

//         }

//       }
//     } while ( u8g2.nextPage() );
  


//   // sevseg.refreshDisplay();   

//   int xValue = analogRead(xPin);
//   int yValue = analogRead(yPin);
//   int joystickButtonState = digitalRead(joystickButtonPin);


//   if (joystickButtonState == LOW && !jumping){
//     Serial.println("Jump");
//     matrixDisplayChar = "x";
//     jumping = true;
//   }
//   else if (joystickButtonState == HIGH && jumping){
//     matrixDisplayChar = "o";
//     jumping = false;
//   }

//   if (!movingX){
//     if (xValue < 400){
//       Serial.println("Left");
//       matrixDisplayX = max(matrixDisplayX - 1, 1);
//       movingX = true;
//     }
//     else if (xValue > 600){
//       Serial.println("Right");
//       matrixDisplayX = min(matrixDisplayX + 1, 6); // 8 columns total, max index 6
//       movingX = true;
//     }
//   }
//   else{
//     if (xValue >= 400 && xValue <= 600){
//       movingX = false;
//     }
//   }

//   if (!movingY){
//     if (yValue < 400){
//       Serial.println("Up");
//       matrixDisplayY = max(matrixDisplayY - 1, 1); // min y to keep dot visible
//       movingY = true;
//     }
//     else if (yValue > 600){
//       Serial.println("Down");
//       matrixDisplayY = min(matrixDisplayY + 1, 6); // 8 rows total, max index 6
//       movingY = true;
//     }
//   }
//   else{
//     if (yValue >= 400 && yValue <= 600){
//       movingY = false;
//     }
//   }


//   // if(Serial.available()){
//   //   char c = Serial.read();
//   //   buttonState = digitalRead(buttonPin);
//   //   if(buttonState == HIGH){
//   //     Serial.println(char(c - 32));
//   //   }
//   //   else{
//   //     Serial.println(c);
//   //   }
//   // }

//   clkPinCurrent = digitalRead(clkPin);

//   if (clkPinLast == LOW && clkPinCurrent == HIGH){
//     if (digitalRead(dtPin) == HIGH){
//       if (count > 0){
//         count = 0;
//       }
//       else count = -1;
//     }
//     else if(count < 0){
//       count = 0;
//     }
//     else count = 1;

//     currentContrast -= count * 15;

//     // currentSegmentedNumber -= count;
//     // if (currentSegmentedNumber < 0){
//     //   currentSegmentedNumber = 9;
//     // }
//     // else if (currentSegmentedNumber > 9){
//     //   currentSegmentedNumber = 0;
//     // }

//     // sevseg.setNumber(currentSegmentedNumber);
    
//     Serial.println(count);
//   }

//   clkPinLast = clkPinCurrent;

// }