#include <Arduino.h>
#include <cstdint>

// [Код Enum MatrixLine та struct LEDAddr залишається без змін]
enum MatrixLine : uint8_t {
    L_A = 0, L_B = 1, L_V = 2, L_G = 3, L_D = 4, L_E = 5, L_ZH = 6, L_Z = 7,
    L_N1 = 8, L_N2 = 9, L_N3 = 10, L_N4 = 11, L_N5 = 12, L_N6 = 13, L_N7 = 14, L_N8 = 15,
    LINE_COUNT = 16
};

struct LEDAddr { MatrixLine anode; MatrixLine cathode; };

// Ваші перевірені GPIO
inline uint8_t gpio_pin[LINE_COUNT] = {
    21, 22, 18, 19, 5, 17, 16, 4,   // А-З
    23, 25, 26, 27, 14, 13, 12, 2    // 1-8
};

// [Ваша таблиця led_matrix[8][8] залишається без змін]
static constexpr LEDAddr led_matrix[8][8] = {
    { {L_D, L_N4}, {L_V, L_D}, {L_G, L_D}, {L_D, L_N7}, {L_E, L_D}, {L_D, L_N6}, {L_D, L_N2}, {L_D, L_N1} },
    { {L_N4, L_B}, {L_V, L_B}, {L_G, L_B}, {L_N7, L_B}, {L_E, L_B}, {L_N6, L_B}, {L_N2, L_B}, {L_N1, L_B} },
    { {L_N4, L_ZH}, {L_V, L_ZH}, {L_G, L_ZH}, {L_N7, L_ZH}, {L_E, L_ZH}, {L_N6, L_ZH}, {L_N2, L_ZH}, {L_N1, L_ZH} },
    { {L_N4, L_A}, {L_G, L_A}, {L_D, L_A}, {L_N7, L_A}, {L_ZH, L_A}, {L_N6, L_A}, {L_N2, L_A}, {L_N1, L_A} },
    { {L_N4, L_N5}, {L_V, L_N5}, {L_G, L_N5}, {L_N7, L_N5}, {L_E, L_N5}, {L_N6, L_N5}, {L_N2, L_N5}, {L_N1, L_N5} },
    { {L_N4, L_Z}, {L_V, L_Z}, {L_G, L_Z}, {L_N7, L_Z}, {L_E, L_Z}, {L_N6, L_Z}, {L_N2, L_Z}, {L_N1, L_Z} },
    { {L_N4, L_N3}, {L_V, L_N3}, {L_D, L_N3}, {L_N7, L_N3}, {L_ZH, L_N3}, {L_N6, L_N3}, {L_N2, L_N3}, {L_N1, L_N3} },
    { {L_N4, L_N8}, {L_V, L_N8}, {L_G, L_N8}, {L_N7, L_N8}, {L_E, L_N8}, {L_N6, L_N8}, {L_N2, L_N8}, {L_N1, L_N8} }
};

void gpio_set_high(uint8_t pin) { pinMode(pin, OUTPUT); digitalWrite(pin, HIGH); }
void gpio_set_low(uint8_t pin)  { pinMode(pin, OUTPUT); digitalWrite(pin, LOW);  }
void gpio_set_input(uint8_t pin) { pinMode(pin, INPUT); }

void matrix_all_off() {
    for (uint8_t i = 0; i < LINE_COUNT; ++i) gpio_set_input(gpio_pin[i]);
}

// Покращена функція малювання
void matrix_draw_frame(const uint8_t frame[8]) {
    for (uint8_t row = 0; row < 8; ++row) {
        uint8_t rowData = frame[row];
        for (uint8_t col = 0; col < 8; ++col) {
            if ((rowData >> (7 - col)) & 0x01) {
                const LEDAddr& addr = led_matrix[row][col];
                
                // Вмикаємо
                gpio_set_high(gpio_pin[addr.anode]);
                gpio_set_low(gpio_pin[addr.cathode]);
                
                delayMicroseconds(600); // Час світіння (експериментуйте 400-800)
                
                // Вимикаємо
                gpio_set_input(gpio_pin[addr.anode]);
                gpio_set_input(gpio_pin[addr.cathode]);
                
                delayMicroseconds(50); // "Dead time" для розряду ємності
            }
        }
    }
}

void setup() {
    Serial.begin(115200);
    matrix_all_off();
}

void loop() {
    static const uint8_t smiley[8] = {
        0b00111100, 0b01000010, 0b10100101, 0b10000001,
        0b10100101, 0b10011001, 0b01000010, 0b00111100
    };
    matrix_draw_frame(smiley);
}