/*
 * RENAULT TO PIONEER REMOTE INTERFACE v1.1 - DEBUG MODE
 */

const int rows[] = {A0, A1, A2}; 
const int cols[] = {A3, A4, A5}; 

//A0 : Blue
//A1 : Orange White
//A2 : Blue White
//A3 : Green White !!! Not used, same as Blue White!!!
//A4 : Green
//A5 : Orange

// Optocoupler outputs
const int pSource = 2;
const int pMute   = 3;
const int pTrackU = 4; 
const int pTrackD = 5; 
const int pVolU   = 6; 
const int pVolD   = 7;

int lastActivePin = -1;

// Helper to print out button names
String getButtonName(int pin) {
  switch (pin) {
    case pSource: return "SOURCE";
    case pMute:   return "MUTE (Combo)";
    case pTrackU: return "TRACK UP";
    case pTrackD: return "TRACK DOWN";
    case pVolU:   return "VOLUME UP";
    case pVolD:   return "VOLUME DOWN";
    default:      return "NONE";
  }
}

void setup() {
  Serial.begin(9600); 
  Serial.println("--- Renault Remote Debugger Started ---");

  for (int i = 0; i < 3; i++) {
    pinMode(rows[i], INPUT);
    pinMode(cols[i], INPUT); 
  }
  
  for (int i = 2; i <= 7; i++) {
    pinMode(i, OUTPUT);
    digitalWrite(i, LOW);
  }
}

void loop() {
  int currentButtonPressed = -1;
  bool volUpDetected = false;
  bool volDownDetected = false;

  // Matrix scanning
  for (int r = 0; r < 3; r++) { 
    pinMode(rows[r], OUTPUT);
    digitalWrite(rows[r], LOW);

    for (int c = 1; c < 3; c++) {
      if (digitalRead(cols[c]) == LOW) {
        Serial.print("Matrix -> Row: "); Serial.print(r);
        Serial.print(" Column: "); Serial.println(c);


        if (r == 2 && c == 2) volDownDetected = true;
        else if (r == 1 && c == 2) volUpDetected = true;
        else if (r == 0 && c == 2) currentButtonPressed = pSource;
        else if (r == 2 && c == 1) currentButtonPressed = pTrackD;
        else if (r == 0 && c == 1) currentButtonPressed = pTrackU;
      }
    }
    digitalWrite(rows[r], HIGH);
    pinMode(rows[r], INPUT);
  }

  if (volUpDetected && volDownDetected) {
    currentButtonPressed = pMute;
  } 
  else if (volUpDetected) {
    currentButtonPressed = pVolU;
  } 
  else if (volDownDetected) {
    currentButtonPressed = pVolD;
  }

  if (currentButtonPressed != -1) {
    if (currentButtonPressed != lastActivePin) { 
      Serial.print("Radio Command -> ");
      Serial.println(getButtonName(currentButtonPressed));
    }
    
    digitalWrite(currentButtonPressed, HIGH);
    lastActivePin = currentButtonPressed;
    
    if (currentButtonPressed == pTrackU || currentButtonPressed == pTrackD || currentButtonPressed == pMute) {
       delay(120); 
    }
  } 
  else {
    if (lastActivePin != -1) {
      Serial.println("Button released.");
      delay(20); 
      for(int i=2; i<=7; i++) digitalWrite(i, LOW);
      lastActivePin = -1;
    }
  }
  delay(10); 
}
