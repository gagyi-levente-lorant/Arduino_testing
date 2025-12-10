
// #include <Arduino.h>
// #include <U8g2lib.h>

// #ifdef U8X8_HAVE_HW_SPI
// #include <SPI.h>
// #endif
// #ifdef U8X8_HAVE_HW_I2C
// #include <Wire.h>
// #endif

// U8G2_MAX7219_8X8_1_4W_SW_SPI u8g2(U8G2_R1, /* clock=*/ 11, /* data=*/ 12, /* cs=*/ 10, U8X8_PIN_NONE);

// void setup(void) {
//   u8g2.begin();
//   u8g2.enableUTF8Print();		// enable UTF8 support for the Arduino print() function
// }

// void loop(void) {
//     u8g2.firstPage();
//     do {
//         u8g2.setFont(u8g2_font_micro_tr);  // Very small font
//         u8g2.drawStr(1, 7, ".");  // y=7 to fit in 8 pixels height
//     } while ( u8g2.nextPage() );
//     delay(1000);
// }
