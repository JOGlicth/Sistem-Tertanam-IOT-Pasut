void inRtc() {  //Fungsi Untuk RTC
  Serial.print("Initializing RTC...");

  if (!rtc.begin()) {      //Jika RTC tidak terbaca
    while (1) delay(100);  //Menghentikan oprasi lain (hanya melakukan oprasi pada diri sendiri)
  }
}
void ambilWaktu() {                                 //mengambil waktu dari RTC
  DateTime now = rtc.now() + TimeSpan(0, 0, 0, 0);  //mengambil waktu secara realtime
  sprintf(timeString, "%02d/%02d/%04d %02d:%02d",   //format tanggal (MM/DD/YYYY HH:MM:SS)
          now.day(), now.month(), now.year(),       // Nilai-nilai yang diambil dari objek datetime (now)
          now.hour(), now.minute());                //
  Serial.println(timeString);                       //Menampilkan tanggal pada serial monitor
}


void setTimer() {
}