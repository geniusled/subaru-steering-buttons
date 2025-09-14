// inspired from https://github.com/bigevtaylor/arduino-swc/blob/master/arduino-swc.ino

// #define MODE MODE_CALIBRATE  // to have values printed in serial
#include <Arduino.h>
#include <AceButton.h>
using namespace ace_button;

// Set the SWC input A PIN
static const uint8_t BUTTON_PIN_A = GPIO_NUM_34;
// static const uint8_t BUTTON_PIN_A = GPIO_NUM_13;
// Set the SWC input B PIN
static const uint8_t BUTTON_PIN_B = GPIO_NUM_35;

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

static const int numpins = 9;
byte const outPins [numpins] = {SW_1_A,SW_2_A,SW_3_A,SW_4_A,SW_5_A,SW_1_B,SW_2_B,SW_3_B,SW_4_B};

// Create 10 AceButton objects, with their virtual pin number 0 to 8.
// Each virtual PIN relates to a resistance value on the ladder
static const uint8_t NUM_BUTTONS = 5;
static const uint8_t NUM_BUTTONS_B = 4;
static AceButton b0((uint8_t) 0);
static AceButton b1(1);
static AceButton b2(2);
static AceButton b3(3); 
static AceButton b4(4); 
static AceButton b5(5); 
static AceButton b6(6); 
static AceButton b7(7); 
static AceButton b8(8); 

// swc1 line
static AceButton* const BUTTONS[NUM_BUTTONS] = {
    &b0, &b1, &b2, &b3, &b4 
};
// swc2 line
static AceButton* const BUTTONS_B[NUM_BUTTONS_B] = {
    &b5, &b6, &b7, &b8
};


// Define the ADC voltage levels for each button.
// For 4 buttons, we need 5 levels.
// These values are read from SWC buttons, '08 Ford BF
static const uint8_t NUM_LEVELS = NUM_BUTTONS + 1;
static const uint8_t NUM_LEVELS_B = NUM_BUTTONS_B + 1;
static const uint16_t LEVELS[NUM_LEVELS] = {
  0 /* B1 SEEK > / SOURCE */,
  1243 /* SEEK <  / OFF HOOK*/,
  2352 /* VOL +   / ON  HOOK*/,
  3216 /* VOL -   / TALK */,
  3780 /* MUTE */,
  4095 /* Open */,
};
static const uint16_t LEVELS_B[NUM_LEVELS_B] = {
  0 /* SOURCE */,
  1243 /* OFF HOOK*/,
  2352 /* ON  HOOK*/,
  3216 /* TALK */,
  4095 /* Open */, 
};

static const uint8_t swc_states[] = {
  0, // open
  1, // seek >
  2, // seek <
  3, // vol +
  4, // vol -
  5, // mute
  6, // source
  7, // off hook
  8, // on hook
  9  // talk
};

// The LadderButtonConfig constructor binds the AceButton to the
// LadderButtonConfig.

static LadderButtonConfig buttonConfig(
  BUTTON_PIN_A, NUM_LEVELS, LEVELS, NUM_BUTTONS, BUTTONS
);
static LadderButtonConfig buttonConfig_B(
  BUTTON_PIN_B, NUM_LEVELS_B, LEVELS_B, NUM_BUTTONS_B, BUTTONS_B
);

void handleEvent(AceButton*, uint8_t, uint8_t);
void handleEvent_B(AceButton*, uint8_t, uint8_t);

void setup() {
delay(1000); // some microcontrollers reboot twice
  Serial.begin(115200); 
  while (!Serial); // Wait until Serial is ready - Leonardo/Micro
  Serial.println(F("setup(): begin"));
  
  // use pull up resistor for input resistor ladders, but looks like that doesnt work so we will add physical pullups...AAARRRDDUIIINOOOOOOO!
  pinMode(BUTTON_PIN_A, INPUT_PULLUP);
  pinMode(BUTTON_PIN_B, INPUT_PULLUP);
  
  // while (1)
  // {
  //   /* code */
  //   pinMode(BUTTON_PIN_A, INPUT_PULLUP);
    
  //   Serial.println(("readA",analogRead(BUTTON_PIN_A)));
  //   Serial.println(("readB",analogRead(BUTTON_PIN_B)));
  //   sleep(1);
  // }
  
  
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
  
  // Configure the ButtonConfig with the event handler.
  buttonConfig.setEventHandler(handleEvent);
  // buttonConfig.setFeature(ButtonConfig::kFeatureClick);
  // buttonConfig.setFeature(ButtonConfig::kFeatureDoubleClick);  
  // buttonConfig.setFeature(ButtonConfig::kFeatureLongPress);
  // buttonConfig.setFeature(ButtonConfig::kFeatureRepeatPress);
  // buttonConfig.setFeature(ButtonConfig::kFeatureSuppressAfterClick);
  // buttonConfig.setFeature(ButtonConfig::kFeatureSuppressClickBeforeDoubleClick);
  // buttonConfig.setFeature(ButtonConfig::kFeatureSuppressAfterLongPress);
  
  // Configure the ButtonConfig with the event handler.
  
  buttonConfig_B.setEventHandler(handleEvent_B);
  // buttonConfig_B.setFeature(ButtonConfig::kFeatureClick);
  
  // buttonConfig_B.setFeature(ButtonConfig::kFeatureDoubleClick);  
  // buttonConfig_B.setFeature(ButtonConfig::kFeatureLongPress);
  // buttonConfig_B.setFeature(ButtonConfig::kFeatureRepeatPress);
  // buttonConfig_B.setFeature(ButtonConfig::kFeatureSuppressAfterClick);
  // buttonConfig_B.setFeature(ButtonConfig::kFeatureSuppressClickBeforeDoubleClick);
  // buttonConfig_B.setFeature(ButtonConfig::kFeatureSuppressAfterLongPress);

  //  Ready digitpot, set wiper to no button
  // pinMode(csPin, OUTPUT);
  digitalWrite(SW_1_A, HIGH);
  digitalWrite(SW_2_A, HIGH);
  digitalWrite(SW_3_A, HIGH);
  digitalWrite(SW_4_A, HIGH);
  digitalWrite(SW_5_A, HIGH);
  
  digitalWrite(SW_1_B, HIGH);
  digitalWrite(SW_2_B, HIGH);
  digitalWrite(SW_3_B, HIGH);
  digitalWrite(SW_4_B, HIGH);
  // SPI.begin();
  // digitalWrite(csPin, LOW);
  // SPI.transfer(wiperTip); // command
  // SPI.transfer(ground); // value
  // SPI.transfer(wiperRing); // command
  // SPI.transfer(255); // float the ring circuit
  // digitalWrite(csPin, HIGH);
  Serial.println(F("setup(): ready"));

}

void loop() {
  // Should be called every 4-5ms or faster, for the default debouncing time
  // of ~20ms.
  buttonConfig.checkButtons();
  buttonConfig_B.checkButtons();
}

// give a state num from lookup table, will set output pins states as binary from that
void setOutputSwc(int state){ 
  // we want state to be 0-9, 0 is none pressed, 9 is last button
  int cmd = swc_states[state];
  uint16_t nineBitValue = cmd & 0x1FF;
  Serial.print("Setting state:");
  Serial.println((cmd));
  // Serial.print(" as: ");
  // Serial.println(F(nineBitValue));

  for (size_t i = 0; i < numpins; i++)
  {
    bool value = 1<<i;
    Serial.println(("Setting pin: ",outPins[i]," to: ",nineBitValue[&value]));
    // digitalWrite(outPins[i],nineBitValue[&value]); // set corresponding pin to corresponding bit, untested
  }
  
}

// In the function for the tip commands we only change resistance for the 
// wiper where the tip is connected. The ring floats and is ignored by the 
// head unit
void wrTip(int digiValue, int delayMs) {
      // digitalWrite(csPin, LOW);
      // SPI.transfer(wiperTip);
      // SPI.transfer(digiValue);
      //Serial.println(" Button Press"); // for debug
      delay(delayMs);
      // SPI.transfer(wiperTip);
      // SPI.transfer(ground);
      Serial.println(" Button Release TIP"); // for debug
      // digitalWrite(csPin, HIGH);
}

void wrTipHold(int digiValue) {
      // digitalWrite(csPin, LOW);
      // SPI.transfer(wiperTip);
      // SPI.transfer(digiValue);
      Serial.println(" Hold TIP"); // for debug
      // digitalWrite(csPin, HIGH);
}

void wrTipRelease() {
      // digitalWrite(csPin, LOW);
      // SPI.transfer(wiperTip);
      // SPI.transfer(ground);
      Serial.println(" Button Release TIP"); // for debug
      // digitalWrite(csPin, HIGH);
}

// For ring functions the wiper for the tip is where resistance is applied
// in combination with taking the ring to ground
void wrRing(int digiValue, int delayMs) {
      // digitalWrite(csPin, LOW);
      // SPI.transfer(wiperRing);
      // SPI.transfer(ground);
      Serial.println(" Select Ring, ground"); // for debug
      // SPI.transfer(wiperTip);
      // SPI.transfer(digiValue);
      Serial.println(" Select Tip, button"); // for debug
      delay(delayMs);
      // SPI.transfer(wiperTip);
      // SPI.transfer(ground);
      // SPI.transfer(wiperRing);
      // SPI.transfer(255); // float
      //Serial.println(" Button Release Ring"); // for debug
      // digitalWrite(csPin, HIGH);
}

void handleEvent_B(AceButton* button, uint8_t eventType, uint8_t /* buttonState */) {

  uint8_t swButton = button->getPin();
  uint8_t swPress = (eventType);


  // Print out a message for all analogue events for debug
  Serial.print(F("handleEvent_B(): "));
  Serial.print(F("virtualPin: "));
  Serial.print(swButton);
  Serial.print(F("; eventType: "));
  Serial.println(swPress);
}

// The event handler for the button.
void handleEvent(AceButton* button, uint8_t eventType, uint8_t /* buttonState */) {

  uint8_t swButton = button->getPin();
  uint8_t swPress = (eventType);


  // Print out a message for all analogue events for debug
  Serial.print(F("handleEvent(): "));
  Serial.print(F("virtualPin: "));
  Serial.print(swButton);
  Serial.print(F("; eventType: "));
  Serial.println(swPress);

// if (swButton ==1)
// {
//   /* code */
// Serial.print(F("BUTTON: "));
// Serial.print(F(swButton));
// if (swPress == 0)
// {
//   /* code */
//   setOutputSwc(swc_states[1]); //state 1 is seek >
//   Serial.println(F(" PRESSED"));
// }
// else if (swPress == 1)
// {
//   /* code */
//   setOutputSwc(swc_states[0]); //state 0 is none pressed
//   Serial.println(F("UP"));
// }



// if (swButton == 0) // Seek >
// {
//   if (swPress == 0) // Down
//   {
//     setOutputSwc(swc_states[1]); //state 1 is seek >
//   }
//   else if (swPress ==1) // Up
//   {
//     setOutputSwc(swc_states[0]); //state 0 is no action
//   }
// }
// if (swButton == 1) // Seek <
// {
//   if (swPress == 0) // Down
//   {
//     setOutputSwc(swc_states[2]); //state 2 is seek >
//   }
//   else if (swPress ==1) // Up
//   {
//     setOutputSwc(swc_states[9]); //state 9 is no action
//   }
// }
// }
  
//   if ((swButton == 0) && (swPress == 0)) {
//       ///Serial.println(" VOL DOWN Click"); // for debug
//       wrTip(55, 50); // 24kOhm
//   }

// // Volume Down, Hold
//   if ((swButton == 0) && (swPress == 4)) {
//       //Serial.println(" VOL DOWN Hold"); // for debug
//       wrTipHold(55); // 24kOhm
//   }

// // Volume Down, Release Hold
//   if ((swButton == 0) && (swPress == 6)) {
//       //Serial.println(" VOL DOWN Release Hold"); // for debug
//       wrTipRelease();
//   }

// // Volume Up, Single Click
// // A pressed event is the most responsive for volume control
//   if ((swButton == 1) && (swPress == 0)) {
//       //Serial.println(" VOL UP");
//       wrTip(42, 50); // 16kOhm
//   }

// // Volume Up, Hold
//   if ((swButton == 1) && (swPress == 4)) {
//       //Serial.println(" VOL UP Hold");
//       wrTipHold(42); // 16kOhm
//   }

// // Volume Up, Release
//   if ((swButton == 1) && (swPress == 6)) {
//       //Serial.println(" VOL UP Release Hold");
//       wrTipRelease();
//   }

// /*
// * Relase is suppressed and clicked is delayed, these events catch click and 
// * double-click with a reasonale delay for the track & seek -/+ functions
// * and source button functions. A slight delay in these functions is acceptable UX.
// * At least, I think so anyway :)
// */

// // Next Track
//   if ((swButton == 2) && (swPress == 2)) {
//       //Serial.println(" Next Track");
//       wrTip(19, 50); // 8kOhm
//   }

// // Previous Track
//   if ((swButton == 2) && (swPress == 3)) {
//       //Serial.println(" Previous Track");
//       wrTip(27, 50); // 11,25kOhm
//   }

// //  Seek Series (DAB or Radio)
//   if ((swButton == 2) && (swPress == 4)) {
//       //Serial.println(" Voice Control");
//       wrTip(100, 50); // 62,75kOhm
//     }

// //  Source
//   if ((swButton == 3) && (swPress == 2)) {
//       //Serial.println(" Source");
//       wrTip(2, 50); // 1.2kOhm
//   } 

// //  Voice Control
// //  if ((swButton == 3) && (swPress == 4)) {
// //      Serial.println(" Voice Control");
// //      wrRing(232, 1000); // 38-88kOhm hold
// //    }

// //  Hang-up
//   if ((swButton == 3) && (swPress == 3)) {
//       Serial.println(" Hang-up");
//       wrRing(14, 50); // 5kOhm
//     }
}