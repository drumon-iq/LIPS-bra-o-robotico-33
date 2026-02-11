#define STEPS 1600
// pin connections
const int dirPin = 27; // direction pin
const int stepPin = 26; // step pin

int direction = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(dirPin, OUTPUT);
  pinMode(stepPin, OUTPUT);
  // set direction of rotation to clockwise
  digitalWrite(dirPin, direction);
}

void loop() {
  for (int i=0; i<STEPS; i++) {
    // take one step
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(500);
    // pause before taking next step
    digitalWrite(stepPin, LOW);
    delayMicroseconds(500);
  }

  direction = (direction == HIGH) ? LOW : HIGH;

  digitalWrite(dirPin, direction);
}
