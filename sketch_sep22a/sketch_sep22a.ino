int leds[] = {13, 12, 11, 9, 8, 7, 6, 5, 4}; // 9 LEDs
int numLeds = 9;
int currentMode = 0;           // 0 = OFF, 1 = All ON, 2 = Mode1, 3 = Mode2, 4 = Mode3
int stepIndex = 0;             // Tracks which step in pattern
unsigned long previousMillis = 0;
int interval = 200;            // time per step in milliseconds
int bounceIndex = 0;          // Current LED in the array
int direction = 1;            // 1 = forward, -1 = backward
int waveLength = 3;           // number of LEDs lit at the same time
String customPattern = "";
int customInterval = 0;       // Fixed typo

// ====== Setup ======
void setup() {
  Serial.begin(9600);
  for (int i = 0; i < numLeds; i++) {
    pinMode(leds[i], OUTPUT);
  }
  allOff();
}

// ====== Main Loop ======
void loop() {
  // Check for serial input - FIXED: moved read inside loop
  if (Serial.available() > 0) {
    char command = Serial.read();  // Read here, not at declaration
    
    if (command == '1') currentMode = 1; // All ON
    else if (command == '2') currentMode = 2; // Mode1: sequence
    else if (command == '3') currentMode = 3; // Mode2: pairs
    else if (command == '4') currentMode = 4; // Mode3: all ON then OFF one by one
    else if (command == '5') currentMode = 5;
    else if (command == '6') currentMode = 6;
    else if (command == '7') currentMode = 7;
    else if (command == '0') currentMode = 0; // All OFF
  }

  // Run the selected mode
  switch (currentMode) {
    case 0: allOff(); break;
    case 1: allOn(); break;
    case 2: runMode1(); break;
    case 3: runMode2(); break;
    case 4: runModeWave(); break;
    case 5: runModePingPongSeries(); break;
    case 6: runModeTwinkle(); break;
    case 7: customMode(); break;
  }
}

// ====== Helper Functions ======
void allOn() {
  for (int i = 0; i < numLeds; i++) digitalWrite(leds[i], HIGH);
}

void allOff() {
  for (int i = 0; i < numLeds; i++) digitalWrite(leds[i], LOW);
}

// ====== Modes ======

// Mode1: LEDs turn on one by one in sequence
void runMode1() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    allOff();
    digitalWrite(leds[stepIndex], HIGH);
    stepIndex = (stepIndex + 1) % numLeds;
  }
}

// Mode2: Alternate pairs (first half vs second half)
void runMode2() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    allOff();
    
    // First half vs second half
    if (stepIndex == 0) {
      for (int i = 0; i < numLeds; i += 2) digitalWrite(leds[i], HIGH); // even LEDs
    } else if (stepIndex == 1) {
      for (int i = 1; i < numLeds; i += 2) digitalWrite(leds[i], HIGH); // odd LEDs
    }
    
    stepIndex = (stepIndex + 1) % 2;
  }
}

// Mode3: All ON then turn OFF one by one
void runMode3() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    if (stepIndex == 0) {
      allOn();
    } else {
      digitalWrite(leds[stepIndex - 1], LOW); // turn off one by one
    }

    stepIndex = (stepIndex + 1) % (numLeds + 1); // +1 to include all ON step
  }
}

// ====== Wave Mode ======
void runModeWave() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    allOff(); // turn off all LEDs

    // Turn on the wave LEDs
    for (int i = 0; i < waveLength; i++) {
      int ledPos = stepIndex + i;
      if (ledPos >= 0 && ledPos < numLeds) {
        digitalWrite(leds[ledPos], HIGH);
      }
    }

    // Move the wave
    stepIndex += direction;

    // Reverse direction at ends
    if (stepIndex >= numLeds - waveLength) direction = -1; // reached last position
    else if (stepIndex <= 0) direction = 1;               // reached first position
  }
}

void runModePingPongSeries() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    // Turn off all LEDs
    for (int i = 0; i < numLeds; i++) digitalWrite(leds[i], LOW);

    // Turn on the current LED
    digitalWrite(leds[bounceIndex], HIGH);

    // Move to next LED
    bounceIndex += direction;

    // Reverse direction at the ends
    if (bounceIndex >= numLeds - 1) direction = -1; // reached last LED
    else if (bounceIndex <= 0) direction = 1;       // reached first LED
  }
}

void runModeTwinkle() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    allOff(); // turn off all LEDs

    // Pick a random LED
    int randomLED = random(0, numLeds); // 0 to numLeds-1
    digitalWrite(leds[randomLED], HIGH);
  }
}

void customMode(){
    // This mode should execute a random pattern
    // Don't read Serial here - it's already handled in loop()
    
    // You can implement random mode behavior here
    // For example, randomly execute one of the other modes:
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;
        
        int randomMode = random(2, 7); // Random mode between 2-6
        switch (randomMode) {
            case 2: runMode1(); break;
            case 3: runMode2(); break;
            case 4: runModeWave(); break;
            case 5: runModePingPongSeries(); break;
            case 6: runModeTwinkle(); break;
        }
    }
}



