void inOled() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {  //mencoba Komunikasi oled dan alamat I2C
    Serial.println(F("SSD1306 allocation failed"));            //Jika inisiasi gagal maka akan menampilkan
    for (;;)                                                   //tidak akan berlanjut lagi(oled terjebak disini)
      ;
  }
  display.clearDisplay();  //membersihkan oled
  // delay(1000);             //jeda selama 1 detik
}

void tampilWaktu() {
  DateTime now = rtc.now() + TimeSpan(0, 0, 0, 0);  // Ambil waktu saat ini dari RTC
  display.fillRect(0, 0, 128, 10, BLACK);           //Membuat garis atas layar kosong,koordinat x=0, y=0 hingga lebar 128 pixel dan tinggi 10 pixel
  display.setTextSize(1);                           //Ukuran Teks pada oled
  display.setTextColor(SSD1306_WHITE);              //mengatur warna teks
  sprintf(timeString, "%02d/%02d/%04d %02d:%02d",   //format tanggal (MM/DD/YYYY HH:MM)
          now.day(), now.month(), now.year(),       // Nilai-nilai yang diambil dari objek datetime (now)
          now.hour(), now.minute());                // waktu Jam dan menit
  display.setCursor(0, 0);                          // Atur posisi kursor text pada oled
  display.println(timeString);                      //menampilkan tanggal pada oled
  display.display();                                // Tampilkan semua di layar
}

void tampilkantinggi() {

  display.fillRect(65, 20, SCREEN_WIDTH, SCREEN_HEIGHT, BLACK);  //Membuat garis atas layar kosong
  display.setTextSize(1);                                        //Mengatur Posisi text
  display.setTextColor(WHITE);                                   //Mengatur warna text
  display.setCursor(65, 20);                                     //Atur posisi teks pada oled
  display.println(C);                                            //menampilkan tinggi
  display.setCursor(115, 20);                                    //Atur posisi Teks pada Oled
  display.println(F("cm"));                                      //menampilkan jarak dalam cm
  display.setCursor(65, 40);                                     //Atur posisi teks pada oled
  display.println(B);                                            //menampilkan tinggi
  display.setCursor(115, 40);                                    //Atur posisi Teks pada Oled
  display.println(F("cm"));                                      //menampilkan kedalaman air satuan cm
  display.display();                                             //Tampilkan semuanya
}

void logo() {
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);       //Menginisialisasi layar OLED
  display.clearDisplay();                          //Membersihkan tampilan oled
  display.drawBitmap(0, 0, myBitmap, 128, 64, 1);  //Menggambar bitmap dengan posisi ditengah
  display.display();                               //Menampilkan semua pada oled
  delay(3000);                                     //jeda selama 3detik
  display.clearDisplay();
  display.setTextSize(1);               //ukuran text pada oled
  display.setTextColor(SSD1306_WHITE);  //Mengatur warna pada teks
  display.setCursor(28, 0);             //atur posisi pada oled
  display.println(F("DATA LOGGER"));    // menampilkan DATA LOGGER pada Oled
  display.setCursor(45, 25);            //atur posisi pada oled
  display.println(F("PASANG"));         // menampilkan PASANG pada Oled
  display.setCursor(45, 50);            //atur posisi pada oled
  display.println(F("SURUT"));          // menampilkan SURUT pada Oled
  display.display();                    //Menampilkan semua pada oled
  delay(2000);
}