#include <Arduino.h>
#include <vector>

std::vector<int> v;

void setup() {
    Serial.begin(115200);

    Serial.printf("sizeof(v) = %d\n", sizeof(v));
    v.push_back(100);
    Serial.printf("size = %d; capacity = %d;\n", v.size(), v.capacity());
    v.push_back(250);
    Serial.printf("size = %d; capacity = %d;\n", v.size(), v.capacity());
    v.push_back(500);
    Serial.printf("size = %d; capacity = %d;\n", v.size(), v.capacity());
    v.push_back(750);
    Serial.printf("size = %d; capacity = %d;\n", v.size(), v.capacity());
    v.push_back(1000);
    Serial.printf("size = %d; capacity = %d;\n", v.size(), v.capacity());
    Serial.printf("sizeof(v) = %d\n", sizeof(v));
}

void loop() {
}