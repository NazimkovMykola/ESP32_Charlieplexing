#include <Arduino.h>

// [Тут залишаються ваші Enum MatrixLine та struct LEDAddr]
enum MatrixLine : uint8_t {
    L_A = 0, L_B = 1, L_V = 2, L_G = 3, L_D = 4, L_E = 5, L_ZH = 6, L_Z = 7,
    L_N1 = 8, L_N2 = 9, L_N3 = 10, L_N4 = 11, L_N5 = 12, L_N6 = 13, L_N7 = 14, L_N8 = 15,
    LINE_COUNT = 16
};

struct LEDAddr { MatrixLine anode; MatrixLine cathode; };

inline uint8_t gpio_pin[LINE_COUNT] = {
    21, 22, 18, 19, 5, 17, 16, 4,
    23, 25, 26, 27, 14, 13, 12, 2 
};

// Використовуємо останній варіант масиву, де ми додали 8-й стовпчик
static constexpr LEDAddr led_matrix[8][8] = {
    { {L_D,L_N4},  {L_N4,L_A},  {L_N4,L_B},  {L_N4,L_ZH}, {L_N4,L_N5}, {L_N4,L_Z},  {L_N4,L_N3}, {L_A,L_N4} }, 
    { {L_V,L_D},   {L_V,L_B},   {L_V,L_ZH},  {L_V,L_N5},  {L_V,L_Z},   {L_V,L_N3},  {L_V,L_N8},  {L_B,L_V}  },
    { {L_G,L_D},   {L_G,L_B},   {L_G,L_ZH},  {L_G,L_N5},  {L_G,L_Z},   {L_G,L_N3},  {L_G,L_N8},  {L_ZH,L_G} },
    { {L_N7,L_A},  {L_N7,L_B},  {L_N7,L_ZH}, {L_G,L_ZH},  {L_N7,L_N5}, {L_N7,L_Z},  {L_N7,L_N3}, {L_N5,L_N7}},
    { {L_E,L_D},   {L_E,L_B},   {L_E,L_ZH},  {L_E,L_A},   {L_E,L_N5},  {L_E,L_Z},   {L_E,L_N3},  {L_Z,L_E}  },
    { {L_ZH,L_D},  {L_N6,L_B},  {L_N6,L_ZH}, {L_N6,L_A},  {L_N6,L_N5}, {L_N6,L_Z},  {L_N6,L_N3}, {L_N3,L_N6}},
    { {L_N2,L_D},  {L_N2,L_B},  {L_N2,L_ZH}, {L_N2,L_A},  {L_N2,L_N5}, {L_N2,L_Z},  {L_N2,L_N3}, {L_N8,L_N2}},
    { {L_N1,L_D},  {L_N1,L_B},  {L_N1,L_ZH}, {L_N1,L_A},  {L_N1,L_N5}, {L_N1,L_Z},  {L_N1,L_N3}, {L_D,L_N1} }
};

void matrix_all_off() {
    for (uint8_t i = 0; i < LINE_COUNT; ++i) pinMode(gpio_pin[i], INPUT);
}

void setup() {
    Serial.begin(115200);
    matrix_all_off();
    Serial.println("Засвічуємо всі діоди...");
}

void loop() {
    // Проходимо по всіх рядках і стовпчиках
    for (uint8_t r = 0; r < 8; r++) {
        for (uint8_t c = 0; c < 8; c++) {
            const LEDAddr& addr = led_matrix[r][c];
            
            // Вмикаємо один піксель
            pinMode(gpio_pin[addr.anode], OUTPUT);
            digitalWrite(gpio_pin[addr.anode], HIGH);
            pinMode(gpio_pin[addr.cathode], OUTPUT);
            digitalWrite(gpio_pin[addr.cathode], LOW);
            
            // Дуже коротка пауза, щоб око бачило світло, але встигало перемикатися
            delayMicroseconds(300); 
            
            // Вимикаємо піксель перед наступним
            pinMode(gpio_pin[addr.anode], INPUT);
            pinMode(gpio_pin[addr.cathode], INPUT);
        }
    }
}