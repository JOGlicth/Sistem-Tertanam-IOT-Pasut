void masukSleep() {

  print_wakeup_reason();   // Debug alasan wakeup

  // Inisialisasi sensor, SD, RTC, dll sesuai kebutuhan data logger

  ambilData();            // Fungsi ambil dan proses data sensor

  // Konfigurasikan external wakeup
  esp_sleep_enable_ext0_wakeup(WAKEUP_GPIO, 1); // Bangun saat pin HIGH
  rtc_gpio_pullup_dis(WAKEUP_GPIO);
  rtc_gpio_pulldown_en(WAKEUP_GPIO);

  Serial.println("Masuk deep sleep...");
  esp_deep_sleep_start();
}


void ambilData() {
  Serial.println("Bangun dari sleep, ambil data sensor...");
  delay(1000);
  Serial.println("Data berhasil diambil dan diproses.");
}