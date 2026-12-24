#include <Arduino.h>

#define BEET_SEED
//#define BEET_SPROUT
//#define BEET_MIGHTY

const uint8_t PIN_5 = 5;
const uint8_t PIN_6 = 6;

void setup() {
  pinMode(PIN_5, OUTPUT);
  pinMode(PIN_6, OUTPUT);
  digitalWrite(PIN_5, LOW);
  digitalWrite(PIN_6, LOW);
}

#if defined(BEET_SEED)

void blinkInSequence(uint8_t* pins, uint8_t length, uint16_t ms) {
  uint8_t N = length;
  uint8_t status[N];
  uint8_t n = 0;

  for (int i = 0;  i < length; i++) {
    status[i] = LOW;
  }

  unsigned long start = millis();
  unsigned long seqTs = 0;

  while (true) {
    seqTs = millis() - start;

    if (seqTs >= n * ms && seqTs <= (n + 1) * ms) {
      if (status[n] != HIGH) {
        printf("pin %d on (%d)\n", pins[n], seqTs);
        digitalWrite(pins[n], HIGH);
        status[n] = HIGH;
      }
    } else {
      printf("pin %d off (%d)\n", pins[n], seqTs);
      digitalWrite(pins[n], LOW);
      status[n] = LOW;
      n++;
    }

    if (n >= length) {
      break;
    }
  }
}

void loop_impl() {
  uint8_t pins[] = {PIN_5, PIN_6};
  blinkInSequence(pins, 2, 500);
}

#endif

#if defined(BEET_SPROUT) || defined(BEET_MIGHTY)

struct pin_t {
  uint8_t pin;
  uint8_t status;
  uint16_t ms;
};

#endif

#if defined(BEET_SPROUT)

void blinkByPattern(const struct pin_t* pattern, uint8_t length) {
  uint8_t N = length;
  int8_t status[N];
  uint8_t n = 0;

  for (int i = 0; i < length; i++) {
    status[i] = -1;
  }

  unsigned long start = millis();
  unsigned long seqTs = 0;
  unsigned long seqPad = 0;

  while (true) {
    seqTs = millis() - start;

    struct pin_t p = pattern[n];

    if (seqTs >= seqPad && seqTs <= seqPad + p.ms) {
      if (status[n] != p.status) {
        printf("pin %d[%d] (%d)\n", p.pin, p.status, seqTs);
        digitalWrite(p.pin, p.status);
        status[n] = p.status;
      }
    } else {
      seqPad += p.ms;
      n++;
    } 

    if (n >= length) {
      break;
    }
  }
}

const struct pin_t pattern[] = {
    {PIN_5, (uint8_t)HIGH, 100},
    {PIN_5, (uint8_t)LOW, 100},
    {PIN_5, (uint8_t)HIGH, 100},
    {PIN_5, (uint8_t)LOW, 100},
    {PIN_5, (uint8_t)HIGH, 100},
    {PIN_5, (uint8_t)LOW, 500},
    {PIN_6, (uint8_t)HIGH, 100},
    {PIN_6, (uint8_t)LOW, 100},
    {PIN_6, (uint8_t)HIGH, 100},
    {PIN_6, (uint8_t)LOW, 100},
    {PIN_6, (uint8_t)HIGH, 100},
    {PIN_6, (uint8_t)LOW, 500},
  };

void loop_impl() {
  blinkByPattern(pattern, 12);
}

#endif

#if defined(BEET_MIGHTY)

const struct pin_t pattern1[] = {
    {PIN_5, (uint8_t)HIGH, 500},
    {PIN_5, (uint8_t)LOW, 500}
};

const struct pin_t pattern2[] = {
    {PIN_6, (uint8_t)HIGH, 150},
    {PIN_6, (uint8_t)LOW, 150},
};

void blinkByParallelPattern(const pin_t* pattern1, uint8_t length1, const pin_t* pattern2, uint8_t length2) {
  uint8_t N1 = length1;
  uint8_t N2 = length2;

  int8_t status1[N1];
  int8_t status2[N2];

  uint8_t n1 = 0;
  uint8_t n2 = 0;

  for (int i = 0; i < N1; i++) {
    status1[i] = -1;
  }

  for (int i = 0; i < N2; i++) {
    status2[i] = -1;
  }

  unsigned long start = millis();
  unsigned long seqPad1 = start;
  unsigned long seqPad2 = start;

  while (true) {
    struct pin_t p1 = pattern1[n1];

    if (millis() - seqPad1 <= p1.ms) {
      if (status1[n1] != p1.status) {
        printf("pin %d[%d] (%d)\n", p1.pin, p1.status, seqPad1);
        digitalWrite(p1.pin, p1.status);
        status1[n1] = p1.status;
      }
    } else {
      seqPad1 = millis();
      status1[n1] = -1;
      n1++;
    } 

    if (n1 == length1) {
      n1 = 0;
    }

    struct pin_t p2 = pattern2[n2];

    if (millis() - seqPad2 <= p2.ms) {
      if (status2[n2] != p2.status) {
        printf("pin %d[%d] (%d)\n", p2.pin, p2.status, seqPad2);
        digitalWrite(p2.pin, p2.status);
        status2[n2] = p2.status;
      }
    } else {
      seqPad2 = millis();
      status2[n2] = -1;
      n2++;
    }

    if (n2 == length2) {
      n2 = 0;
    }
  }
} 

void loop_impl(){ 
  blinkByParallelPattern(pattern1, 2, pattern2, 2);
}

#endif

void loop() {
  loop_impl();
}

