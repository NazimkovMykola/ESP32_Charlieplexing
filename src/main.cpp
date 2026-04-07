#include <Arduino.h>

// Charlieplexing 8x8 LED matrix — ESP32
// Скануємо всі 64 діоди по черзі

#define NUM_PINS 16
#define LED_DELAY_MS 80   // час горіння одного діода (мс)

uint8_t pins[NUM_PINS] = {21, 22, 18, 19, 5, 17, 16, 4, 23, 25, 26, 27, 14, 13, 12, 2};

// Пари {anode_index, cathode_index} — індекси в масиві pins[]
// Витягнуто з матриці адресації (тільки валідні LED, без "-")
struct LEDPair {
  uint8_t anode;   // індекс в pins[]
  uint8_t cathode; // індекс в pins[]
  const char* label;
};

const LEDPair leds[] = {
  // Рядок 1 (anode = pin[8] = GPIO23)
  {8,  4,  "А1"}, {8,  1,  "Б1"}, {8,  6,  "В1"}, {8,  0,  "Г1"},
  {8,  12, "Д1"}, {8,  7,  "Е1"}, {8,  10, "Ж1"}, {8,  15, "З1"},
  // Рядок 2 (anode = pin[9] = GPIO25)
  {9,  4,  "А2"}, {9,  1,  "Б2"}, {9,  6,  "В2"}, {9,  0,  "Г2"},
  {9,  12, "Д2"}, {9,  7,  "Е2"}, {9,  10, "Ж2"}, {9,  15, "З2"},
  // Рядок 3 (anode = pin[13] = GPIO13)
  {13, 4,  "А3"}, {13, 1,  "Б3"}, {13, 6,  "В3"}, {13, 0,  "Г3"},
  {13, 12, "Д3"}, {13, 7,  "Е3"}, {13, 10, "Ж3"}, {13, 15, "З3"},
  // Рядок 4 (anode = pin[5] = GPIO17)
  {5,  4,  "А4"}, {5,  1,  "Б4"}, {5,  6,  "В4"}, {5,  0,  "Г4"},
  {5,  12, "Д4"}, {5,  7,  "Е4"}, {5,  10, "Ж4"}, {5,  15, "З4"},
  // Рядок 5 (anode = pin[14] = GPIO12)
  {14, 4,  "А5"}, {14, 1,  "Б5"}, {14, 6,  "В5"}, {14, 0,  "Г5"},
  {14, 12, "Д5"}, {14, 7,  "Е5"}, {14, 10, "Ж5"}, {14, 15, "З5"},
  // Рядок 6 (anode = pin[3] = GPIO19)
  {3,  4,  "А6"}, {3,  1,  "Б6"}, {3,  6,  "В6"}, {3,  0,  "Г6"},
  {3,  12, "Д6"}, {3,  7,  "Е6"}, {3,  10, "Ж6"}, {3,  15, "З6"},
  // Рядок 7 (anode = pin[2] = GPIO18)
  {2,  4,  "А7"}, {2,  1,  "Б7"}, {2,  6,  "В7"}, {2,  0,  "Г7"},
  {2,  12, "Д7"}, {2,  7,  "Е7"}, {2,  10, "Ж7"}, {2,  15, "З7"},
  // Рядок 8 (anode = pin[11] = GPIO27)
  {11, 4,  "А8"}, {11, 1,  "Б8"}, {11, 6,  "В8"}, {11, 0,  "Г8"},
  {11, 12, "Д8"}, {11, 7,  "Е8"}, {11, 10, "Ж8"}, {11, 15, "З8"},
};

const uint8_t NUM_LEDS = sizeof(leds) / sizeof(leds[0]);

// Вимкнути всі піни (переводимо в INPUT = Hi-Z)
void allPinsFloat() {
  for (int i = 0; i < NUM_PINS; i++) {
    pinMode(pins[i], INPUT);
  }
}

// Запалити один діод: anode HIGH, cathode LOW, решта INPUT
void lightLED(uint8_t anode_idx, uint8_t cathode_idx) {
  allPinsFloat();
  pinMode(pins[cathode_idx], OUTPUT);
  digitalWrite(pins[cathode_idx], LOW);
  pinMode(pins[anode_idx], OUTPUT);
  digitalWrite(pins[anode_idx], HIGH);
}

void setup() {
  Serial.begin(115200);
  allPinsFloat();
  Serial.println("Charlieplex scan start");
}

void loop() {
  for (uint8_t i = 0; i < NUM_LEDS; i++) {
    lightLED(leds[i].anode, leds[i].cathode);
    Serial.printf("LED %2d: %s  (GPIO %d -> %d)\n",
      i + 1,
      leds[i].label,
      pins[leds[i].anode],
      pins[leds[i].cathode]
    );
    delay(LED_DELAY_MS);
  }
  allPinsFloat();
  delay(300); // пауза між повними циклами
}
