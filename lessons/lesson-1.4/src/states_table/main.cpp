#include <Arduino.h>
#include <array>

enum class Mode {Idle, Run, Error };

struct ModeInfo {
    Mode mode;
    const char* name;
    uint8_t code;
};

constexpr std::array<ModeInfo, 3> mode_table = {{
    {Mode::Idle, "Idle", 0},
    {Mode::Run, "Run", 1},
    {Mode::Error, "Error", 2}
}};

const char* getModeName(Mode m) {
    for (ModeInfo mode : mode_table) {
        if (mode.mode == m) {
            return mode.name;
        }
    }
    return nullptr;
}

void setup() {
    Serial.begin(115200);
    for (ModeInfo mode : mode_table) {
        Serial.printf("%s (%d)\n", mode.name, mode.code);
    }
}

void loop() {

}