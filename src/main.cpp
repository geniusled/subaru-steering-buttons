// inspired from https://github.com/bxparks/AceButton/discussions/108

#include <stdint.h>
#include <Arduino.h>
#include <AceButton.h>
using namespace ace_button;
#define CALIBRATE 0
// output pins
static const uint8_t SW_1_A = GPIO_NUM_16; //seek >
static const uint8_t SW_2_A = GPIO_NUM_17; //seek <
static const uint8_t SW_3_A = GPIO_NUM_18; //VOL+
static const uint8_t SW_4_A = GPIO_NUM_19; //VOL-
static const uint8_t SW_5_A = GPIO_NUM_21; //Mute

static const uint8_t SW_1_B = GPIO_NUM_22; //source
static const uint8_t SW_2_B = GPIO_NUM_23; //Off Hook
static const uint8_t SW_3_B = GPIO_NUM_25; //On Hook
static const uint8_t SW_4_B = GPIO_NUM_26; //Talk

// create buttons for Ladder 1
uint8_t ANALOG_PIN1 = GPIO_NUM_34;
AceButton b0(nullptr, 0);
AceButton b1(nullptr, 1);
AceButton b2(nullptr, 2);
AceButton b3(nullptr, 3);
AceButton b4(nullptr, 4);
AceButton b5(nullptr, 5);
AceButton * const BUTTONS1[] = { &b0, &b1, &b2, &b3, &b4, &b5 };
static const uint8_t NUM_LEVELS1 = 7;
static const uint8_t NUM_BUTTONS1 = 6;
const uint16_t LEVELS1[NUM_LEVELS1] = { 
  0 /* vol+ */,
  40,//1000 /* vol-*/,
  275,//1243 /* seek >*/,
  610,//2352 /* seek <*/,
  1090,//3216 /* list*/,
  1910, //3780 /* back */,
  4095,// 4095 /* Open */,
 };
LadderButtonConfig buttonConfig1(ANALOG_PIN1, NUM_LEVELS1, LEVELS1, NUM_BUTTONS1, BUTTONS1);

// create buttons for Ladder 2
uint8_t ANALOG_PIN2 = GPIO_NUM_35;
AceButton c0(nullptr, 0);
AceButton c1(nullptr, 1);
AceButton c2(nullptr, 2);
AceButton c3(nullptr, 3);
AceButton c4(nullptr, 4);
// AceButton c4(nullptr, 4);
AceButton * const BUTTONS2[] = { &c0, &c1, &c2, &c3, &c4};
static const uint8_t NUM_LEVELS2 = 6;
static const uint8_t NUM_BUTTONS2 = 5;
const uint16_t LEVELS2[] = { 
  0 /* Mute */,
  45,//1243 /* Talk*/,
  270,//2352 /* source*/,
  625,//3216 /* off_hook */,
  1102,//3500 /* on_hook */,
  4095 /* Open */,
};
LadderButtonConfig buttonConfig2(ANALOG_PIN2, NUM_LEVELS2, LEVELS2, NUM_BUTTONS2, BUTTONS2);


String swcA[]= {
  "Vol +",
  "Vol -",
  "Seek >",
  "Seek <",
  "List-NA",
  "Back-NA"
};
String swcB[]= {
  "Mute",
  "Talk",
  "Source",
  "Off_Hook",
  "On_Hook",
};


static const uint16_t swcA_states[] = {
  1, // seek >
  2, // seek <
  4, // vol +
  8, // vol -
  16, // mute
  0, // open
};
static const uint16_t swcB_states[] = {
  32, // source
  64, // off hook
  128, // on hook
  256,  // talk
  0, // open
};
static const uint16_t inputswcA_states[] = {
  4, // vol +
  8, // vol -
  1, // seek >
  2, // seek <
  0, // list
  0, // back
  0, // open
};
static const uint16_t inputswcB_states[] = {
  16,   // mute
  256,  // talk
  32,   // source
  64,   // off hook
  128,  // on hook
  0,    // open
};


static const int numpins = 9;
byte const outPins [numpins] = {SW_1_A,SW_2_A,SW_3_A,SW_4_A,SW_5_A,SW_1_B,SW_2_B,SW_3_B,SW_4_B};

void calibrateAnalogRead() {
  static uint16_t prevMillis;

  // The (uint16_t) cast is required on 32-bit processors, harmless on 8-bit.
  uint16_t nowMillis = millis();
  if ((uint16_t) (nowMillis - prevMillis) >= 1000) {
    prevMillis = nowMillis;

    uint16_t val = analogRead(ANALOG_PIN1);
    uint16_t val2 = analogRead(ANALOG_PIN2);
    Serial.print("SWC1: ");
    Serial.println(val);
    Serial.print("SWC2: ");
    Serial.println(val2);
    Serial.println("-");
  }
}

// input: dec number for bin output
void setOutputSwc(int state){ 

  // uint16_t nineBitValue = state & 0x1FF;
  Serial.print("Setting state:");
  Serial.println((state));

  for (size_t i = 0; i < numpins; i++)
  {
    // int value = 1<<i;
    bool bitValue = (state & (1 << i)) != 0;
    Serial.print(("Setting pin: "));
    Serial.print(outPins[i]);
    Serial.print((" to: "));
    // Serial.println((value));
    Serial.println(bitValue ? 0 : 1);
    digitalWrite(outPins[i],!bitValue);
  }
  // digitalWrite(outPins[i],nineBitValue[&value]); // set corresponding pin to corresponding bit, untested
  
}

// Define the event handlers.
void handleEvent1(AceButton* button, uint8_t eventType, uint8_t buttonState) {
  uint8_t swButton = button->getPin();
  uint8_t swPress = (eventType);
  // Serial.print(F("handleEvent1(): "));
  // Serial.print(F("virtualPin: "));
  // Serial.print(swButton);
  // Serial.print(F("; eventType: "));
  // Serial.println(swPress);
  if (swPress == 0)
  {
    Serial.println((swcA[swButton]));
    // setOutputSwc(swcA_states[swButton]);
    setOutputSwc(inputswcA_states[swButton]);
  }
  else if (swPress == 1)
  {
    Serial.println(("BTN Released"));
    setOutputSwc(inputswcA_states[6]);
  };
  
  
};
void handleEvent2(AceButton* button, uint8_t eventType, uint8_t buttonState) {
  uint8_t swButton = button->getPin();
  uint8_t swPress = (eventType);
  // Serial.print(F("handleEvent2(): "));
  // Serial.print(F("virtualPin: "));
  // Serial.print(swButton);
  // Serial.print(F("; eventType: "));
  // Serial.println(swPress);

  if (swPress == 0)
  {
    Serial.println((swcB[swButton]));
    setOutputSwc(inputswcB_states[swButton]);
  }
  else if (swPress == 1)
  {
    Serial.println(("BTN Released"));
    setOutputSwc(inputswcB_states[5]);
  };
};

void setup() {
  delay(1000);
  Serial.begin(115200); 
  while (!Serial); // Wait until Serial is ready - Leonardo/Micro
  Serial.println(F("setup(): begin"));
  if (CALIBRATE)
  {
    while (1)
    {
      calibrateAnalogRead();
      /* code */
    }
    
  }
  
  pinMode(ANALOG_PIN1, INPUT_PULLUP);
  pinMode(ANALOG_PIN2, INPUT_PULLUP);

  // use open drain since we will use 5v resistor ladder
  pinMode(SW_1_A, OUTPUT_OPEN_DRAIN);
  pinMode(SW_2_A, OUTPUT_OPEN_DRAIN);
  pinMode(SW_3_A, OUTPUT_OPEN_DRAIN);
  pinMode(SW_4_A, OUTPUT_OPEN_DRAIN);
  pinMode(SW_5_A, OUTPUT_OPEN_DRAIN);
  
  pinMode(SW_1_B, OUTPUT_OPEN_DRAIN);
  pinMode(SW_2_B, OUTPUT_OPEN_DRAIN);
  pinMode(SW_3_B, OUTPUT_OPEN_DRAIN);
  pinMode(SW_4_B, OUTPUT_OPEN_DRAIN);
  digitalWrite(SW_1_A,HIGH);
  digitalWrite(SW_2_A,HIGH);
  digitalWrite(SW_3_A,HIGH);
  digitalWrite(SW_4_A,HIGH);
  digitalWrite(SW_5_A,HIGH);
  digitalWrite(SW_1_B,HIGH);
  digitalWrite(SW_2_B,HIGH);
  digitalWrite(SW_3_B,HIGH);
  digitalWrite(SW_4_B,HIGH);

  buttonConfig1.setEventHandler(handleEvent1);
  buttonConfig2.setEventHandler(handleEvent2);
}

void checkButtons() {
  static unsigned long prev = millis();

  // sample buttons at 5ms
  unsigned long now = millis();
  if (now - prev > 5) {
    buttonConfig1.checkButtons();
    buttonConfig2.checkButtons();
    prev = now;
  }
}

void loop() {
  checkButtons();
}