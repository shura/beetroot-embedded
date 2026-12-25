#include <Arduino.h>

#define AREA_BAD(a, b) a * b

void setup() {
    Serial.begin(115200);
    Serial.printf("AREA_BAD(2 + 3, 4) = %d\n", AREA_BAD(2 + 3, 4));
}

void loop() {

}