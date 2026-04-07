#include <Arduino.h>

#define NUM_PINS 16
uint8_t pins[NUM_PINS] = {21, 22, 18, 19, 5, 17, 16, 4, 23, 25, 26, 27, 14, 13, 12, 2};

struct LEDPair {
  uint8_t anode;
  uint8_t cathode;
};

// Твоя перевірена карта 64 діодів
const LEDPair leds[64] = {
  {8,4},{8,1},{8,6},{8,0},{8,12},{8,7},{8,10},{8,15},   // Стовпчик 1
  {9,4},{9,1},{9,6},{9,0},{9,12},{9,7},{9,10},{9,15},   // Стовпчик 2
  {13,4},{13,1},{13,6},{13,0},{13,12},{13,7},{13,10},{13,15}, // Стовпчик 3
  {5,4},{5,1},{5,6},{5,0},{5,12},{5,7},{5,10},{5,15},   // Стовпчик 4
  {14,4},{14,1},{14,6},{14,0},{14,12},{14,7},{14,10},{14,15}, // Стовпчик 5
  {3,4},{3,1},{3,6},{3,0},{3,12},{3,7},{3,10},{3,15},   // Стовпчик 6
  {2,4},{2,1},{2,6},{2,0},{2,12},{2,7},{2,10},{2,15},   // Стовпчик 7
  {11,4},{11,1},{11,6},{11,0},{11,12},{11,7},{11,10},{11,15}  // Стовпчик 8
};

// Маски для анімації: Серце, А, Н, Я
const uint8_t heart_frame[8] = {
  0b00000000,
  0b01100110,
  0b11111111,
  0b11111111,
  0b11111111,
  0b01111110,
  0b00111100,
  0b00011000
};

const uint8_t anya_font[3][8] = {
  { // А
    0b00111100,
    0b01000010,
    0b10000001,
    0b10000001,
    0b11111111,
    0b10000001,
    0b10000001,
    0b10000001
  },
  { // Н
    0b10000001,
    0b10000001,
    0b10000001,
    0b11111111,
    0b11111111,
    0b10000001,
    0b10000001,
    0b10000001
  },
  { // Я (Виправлена: компактніша і з ніжкою)
    0b01111110,
    0b10000010,
    0b10000010,
    0b01111110,
    0b00001010,
    0b00010010,
    0b00100010,
    0b01000010
  }
};

void allPinsFloat() {
  for (int i = 0; i < NUM_PINS; i++) pinMode(pins[i], INPUT);
}

void drawFrame(const uint8_t frame[8], int duration_ms) {
  unsigned long start = millis();
  while (millis() - start < duration_ms) {
    for (int row = 0; row < 8; row++) {
      for (int col = 0; col < 8; col++) {
        if ((frame[row] >> (7 - col)) & 0x01) {
          int index = col * 8 + row;
          pinMode(pins[leds[index].anode], OUTPUT);
          digitalWrite(pins[leds[index].anode], HIGH);
          pinMode(pins[leds[index].cathode], OUTPUT);
          digitalWrite(pins[leds[index].cathode], LOW);
          
          delayMicroseconds(350);
          
          pinMode(pins[leds[index].anode], INPUT);
          pinMode(pins[leds[index].cathode], INPUT);
        }
      }
    }
  }
}

void setup() {
  allPinsFloat();
}

void loop() {
  // 1. Сердечко
  drawFrame(heart_frame, 1500);
  delay(200);

  // 2. Ім'я АНЯ
  for (int i = 0; i < 3; i++) {
    drawFrame(anya_font[i], 1000);
    allPinsFloat();
    delay(150);
  }

  // 3. Знову сердечко
  drawFrame(heart_frame, 1500);
  
  allPinsFloat();
  delay(1000); // Пауза перед наступним циклом
}