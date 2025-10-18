void sensorAir() {
  digitalWrite(TRIGPIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGPIN, HIGH);
  delayMicroseconds(20);
  digitalWrite(TRIGPIN, LOW);
  duration = pulseIn(ECHOPIN, HIGH);

  distance_cm = ((duration / 2) * 0.343) / 10.0;  // convert to cm
  jarakbaru = 1.0171 * distance_cm + 0.576;       // calibration
  float C = jarakbaru;
  B = A - C;  // depth calculation

  Serial.print("Jarak Baru (cm): ");
  Serial.println(C);
  Serial.print("kedalaman (cm): ");
  Serial.println(B);

  // Map sensor readings to fields for ThingSpeak update
  number1 = (int)C;  // calibrated distance
  number2 = (int)B;  // depth
  number3 = 0;       // reserved or other sensor data
  number4 = 0;       // reserved or other sensor data

  delay(20000);  // small delay after sensor reading
}