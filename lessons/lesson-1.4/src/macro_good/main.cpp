#include <Arduino.h>

constexpr int area(int a, int b) { return a * b; }

void setup() {
    Serial.begin(115200);
    Serial.printf("area(2 + 3, 4) = %d\n", area(2 + 3, 4));
}

void loop() {

}