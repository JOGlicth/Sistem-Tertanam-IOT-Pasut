void inMicroSD() {
  while (!Serial) {  //Tunggu hingga koneksi Serial Monitor
    ;
  }
  Serial.print("Initializing SD card...");
  if (!SD.begin(5)) {  //Pin CS microSD = 5
    Serial.println("initialization failed!");
    while (1)
      ;
  }
  Serial.println("initialization done.");
}

void simpanData() {
  //nama dari microSD
  myFile = SD.open("/PasangSurut.txt", FILE_APPEND);  //(tidak akan menimpa file yang sudah ada)
  if (myFile) {

    DateTime now = rtc.now() + TimeSpan(0, 0, 0, 0);  //mengambil waktu secara realtime
    sprintf(timeString, "%02d/%02d/%04d %02d:%02d",   //format tanggal (MM/DD/YYYY HH:MM:SS)
            now.day(), now.month(), now.year(),       // Nilai-nilai yang diambil dari objek datetime (now)
            now.hour(), now.minute());
    myFile.print(timeString);        //simpan tanggal yang sudah di set ke dalam micro sd
    myFile.print(", Jarak Baru: ");  //simpan suhu ke dalam micro sd
    myFile.print(C);
    myFile.print(" cm");
    myFile.print(", depth: ");  //simpan suhu ke dalam micro sd
    myFile.print(B);            //simpan nilai suhu yang sudah di dapatkan ke dalam micro sd
    myFile.println(" cm");

    //simpan kode http

    myFile.close();  // Mengakhiri proses penulisan ke file kartu SD
  } else {
    // if the file didn't open, print an error:
    Serial.println("gagal membuka dloger.txt");  //jika microsd gagal maka akan menampilkan
  }
}