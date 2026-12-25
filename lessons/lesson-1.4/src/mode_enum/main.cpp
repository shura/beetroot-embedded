#include <Arduino.h>

enum class Mode {
    Idle, Run 
};

void printMode(Mode m) {
    switch (m) {
        case Mode::Idle:
            Serial.printf("Idle\n");
            break;

        case Mode::Run:
            Serial.printf("Run\n");
            break;
    }
}

void setup() {
    Serial.begin(115200);

    printMode(Mode::Idle);
    printMode(Mode::Run);
}

void loop() {

}