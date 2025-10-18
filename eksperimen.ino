#include <SD.h>                   //Library Micro SD
#include <FS.h>                   //Library Micro SD
#include <Wire.h>                 //Library komunikasi I2C
#include "RTClib.h"               //library RTC
#include "variabel.h"             //Variabel data tanggal dan logo
#include <Adafruit_GFX.h>         //Library mengelolah tampilan Oled
#include <Adafruit_SSD1306.h>     //Library mengelolah tampilan Oled
#include <WiFiManager.h>          // https://github.com/tzapu/WiFiManager
#include <WiFi.h>                 //thing
#include "secrets.h"              //thing
#include "ThingSpeak.h"           // always include thingspeak header file after other header files and custom macros
#define uS_TO_S_FACTOR 1000000ULL /* Conversion factor for micro seconds to seconds */
#define TIME_TO_SLEEP 5 * 60      /* Time ESP32 will go to sleep (in seconds) */

float A = 260.0;  // nilai total jarak sensor ke dasar dermaga dalam cm, sesuaikan dengan kondisi nyata
float B, C;

RTC_DATA_ATTR int Counter = 0;

#define SCREEN_WIDTH 128  //Panjang Oled
#define SCREEN_HEIGHT 64  //Lebar Oled
#define OLED_RESET -1     //pin reset untuk layar OLED
#define TRIGPIN 16
#define ECHOPIN 17                                                         // Echo menggunakan pin 27
#define SCREEN_ADDRESS 0x3C                                                //Alamat komunikasi I2C
#define LOGO_HEIGHT 128                                                    //Ukuran panjang logo pada oled
#define LOGO_WIDTH 64                                                      //Ukuran Lebar logo pada oled
RTC_DS3231 rtc;                                                            //Objek RTC
File myFile;                                                               //Objek MICRO SD
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);  // mendefinisikan dimensi layar OLED (128x64 piksel)
unsigned long previousSaveMillis = 0;                                      // Waktu penyimpanan terakhir
const long saveInterval = 5000;                                            // Interval penyimpanan data (5 detik)

float duration, distance_cm;
float jarakbaru;

int keyIndex = 0;   // your network key Index number (needed only for WEP)
WiFiClient client;  //

unsigned long myChannelNumber = SECRET_CH_ID;     //thing
const char* myWriteAPIKey = SECRET_WRITE_APIKEY;  // thing


int number1 = 0;       //thing
int number2 = 0;       //thing
int number3 = 0;       //thing
int number4 = 0;       //thing
String myStatus = "";  //thing

void setup() {
  Serial.begin(115200);  //Memulai komunikasi Serial
  pinMode(ECHOPIN, INPUT);
  pinMode(TRIGPIN, OUTPUT);

  inOled();     //Menghubungkan ke oled
  logo();       //Menampilkan Logo pada oled
  inMicroSD();  //Menghubungkan Ke MicroSD
  inRtc();      //Menghubungkan ke RTC
  delay(1000);  // put your setup code here, to run once:

  inData();  //ThingSpeak & wifiManager

  // wifi terkoneksi

  //tunggu waktu -> tunggu detiknya = nol

  ambilWaktu();   //Mengambil waktu
  tampilWaktu();  //Menampilkan waktu
}

void loop() {
  sensorAir();
  tampilWaktu();
  tampilkantinggi();
  kirimData();
  simpanData();
  delay(800);
  ambilData();
  masukSleep();
  // put your main code here, to run repeatedly:
}
