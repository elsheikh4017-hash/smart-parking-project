const int entrySensor = 2;
const int exitSensor = 3;

const int slotSensors[4] = {4, 5, 6, 7};

int previousEntry = LOW;
int previousExit = LOW;

int previousSlotState[4];

void setup() {
  Serial.begin(9600);

  pinMode(entrySensor, INPUT_PULLUP);
  pinMode(exitSensor, INPUT_PULLUP);

  for (int i = 0; i < 4; i++) {
    pinMode(slotSensors[i], INPUT_PULLUP);
  }

  previousEntry = digitalRead(entrySensor);
  previousExit = digitalRead(exitSensor);

  // Send initial parking slot states
  for (int i = 0; i < 4; i++) {
    previousSlotState[i] = digitalRead(slotSensors[i]);

    Serial.print("SLOT");
    Serial.print(i + 1);
    Serial.print(",");

    if (previousSlotState[i] == LOW) {
      Serial.println("OCCUPIED");
    } else {
      Serial.println("FREE");
    }
  }

  Serial.println("SYSTEM_READY");
}

void loop() {

  // ENTRY SENSOR
  int entryState = digitalRead(entrySensor);

  if (entryState == LOW && previousEntry == HIGH) {
    Serial.println("ENTRY");
  }

  previousEntry = entryState;


  // EXIT SENSOR
  int exitState = digitalRead(exitSensor);

  if (exitState == LOW && previousExit == HIGH) {
    Serial.println("EXIT");
  }

  previousExit = exitState;


  // FOUR PARKING SLOTS
  for (int i = 0; i < 4; i++) {

    int currentState = digitalRead(slotSensors[i]);

    if (currentState != previousSlotState[i]) {

      Serial.print("SLOT");
      Serial.print(i + 1);
      Serial.print(",");

      if (currentState == LOW) {
        Serial.println("OCCUPIED");
      } else {
        Serial.println("FREE");
      }

      previousSlotState[i] = currentState;
    }
  }

  delay(30);
}
