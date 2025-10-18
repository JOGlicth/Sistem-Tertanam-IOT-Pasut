void inData() {
  WiFiManager wm;
  bool res;
  res = wm.autoConnect("Jonie", "08158475");  // password protected AP

  if (!res) {
    Serial.println("Failed to connect");
    // ESP.restart();
  } else {
    Serial.println("connected...yeey :)");
  }
  delay(500);
  ThingSpeak.begin(client);  // Initialize ThingSpeak

  pinMode(TRIGPIN, OUTPUT);
  pinMode(ECHOPIN, INPUT);
}

void kirimData() {
  sensorAir();
  ThingSpeak.setField(1, number1);  // calibrated distance
  ThingSpeak.setField(2, number2);  // water depth
  ThingSpeak.setField(3, number3);
  ThingSpeak.setField(4, number4);

  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if (x == 200) {
    Serial.println("Update success");
  } else {
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }

  delay(20000);  // wait 20 seconds before next update
}