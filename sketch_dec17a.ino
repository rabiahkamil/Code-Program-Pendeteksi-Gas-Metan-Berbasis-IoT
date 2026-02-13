/*********** BLYNK CONFIG ***********/
#define BLYNK_TEMPLATE_ID "TMPL62TM5MgMX"
#define BLYNK_TEMPLATE_NAME "PROJECT"
#define BLYNK_AUTH_TOKEN "To4syIyYirTHnhgSmBQCtyHbEKr7hN3X"

#define BLYNK_PRINT Serial

/*********** LIBRARIES ***********/
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

/*********** WIFI ***********/
char ssid[] = "duckk"; 
char pass[] = "KITIH2020"; 

/*********** PIN FISIK ***********/
#define MQ4_PIN A0
#define BUZZER_PIN D2
#define DHTPIN 2    // Pin D4 di NodeMCU (GPIO2)
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

/*********** SETTINGS ***********/
int gasLimit = 500;
bool gasAlertSent = false;

void kirimData() {
  // 1. Baca Sensor MQ4
  int gasValue = analogRead(MQ4_PIN);
  
  // 2. Baca Sensor DHT22
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  // --- TAMPILAN SERIAL MONITOR ---
  Serial.println("============================");
  Serial.print("Metana (MQ4) : "); Serial.println(gasValue);
  
  if (isnan(h) || isnan(t)) {
    Serial.println("DHT22        : Error Baca Sensor!");
  } else {
    Serial.print("Suhu         : "); Serial.print(t); Serial.println(" *C");
    Serial.print("Kelembaban   : "); Serial.print(h); Serial.println(" %");
    
    // Kirim ke Blynk Dashboard (Sesuaikan V-Pin di App)
    Blynk.virtualWrite(V1, h);
    Blynk.virtualWrite(V2, t);
  }
  Blynk.virtualWrite(V3, gasValue);
  Serial.println("============================");

  // --- LOGIKA NOTIFIKASI GAS ---
  if (gasValue >= gasLimit) {
    digitalWrite(BUZZER_PIN, HIGH);
    if (!gasAlertSent) {
      // Pemicu Notifikasi ke HP
      Blynk.logEvent("gas_alert", "Peringatan! Gas Metana Terdeteksi: " + String(gasValue));
      gasAlertSent = true;
      Serial.println(">>> NOTIFIKASI DIKIRIM KE SERVER! <<<");
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    // Histeresis: reset flag jika nilai sudah turun di bawah 400
    if (gasValue < 400) { 
      gasAlertSent = false;
    }
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW); // Pastikan buzzer mati di awal
  
  dht.begin();
  
  Serial.println("Menghubungkan ke Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // --- TES JALUR NOTIFIKASI ---
  // Akan mengirim notifikasi ke HP tepat setelah alat berhasil konek
  delay(2000); 
  Blynk.logEvent("gas_alert", "Sistem Monitoring Metana Siap!");
  
  // Atur interval pembacaan data tiap 2 detik
  timer.setInterval(2000L, kirimData);
}

void loop() {
  Blynk.run();
  timer.run();
}