#include <Arduino.h>
#include <array>

std::array<int, 5> a = {100, 250, 500, 750, 1000};

void setup() {
    Serial.begin(115200);
    Serial.printf("sizeof(array<int, 5>) = %d\n", sizeof(a));
}

void loop() {

}