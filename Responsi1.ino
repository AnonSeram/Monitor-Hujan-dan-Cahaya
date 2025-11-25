#define BLYNK_TEMPLATE_ID "TMPL66JQuLc0t"
#define BLYNK_TEMPLATE_NAME "Monitoring Cahaya dan Hujan"


#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// WiFi
char ssid[] = "vivo V25e";
char pass[] = "bismillah";

// PIN SENSOR
#define LDR_PIN A0
#define RAIN_PIN D5

BlynkTimer timer;

// Fungsi untuk mengirim data ke Blynk
void sendSensorData() {
  int cahaya = analogRead(LDR_PIN);   // 0-1023
  int hujan  = digitalRead(RAIN_PIN); // 0 = hujan, 1 = kering

  // Kirim ke Virtual Pin
  Blynk.virtualWrite(V0, cahaya);
  Blynk.virtualWrite(V1, hujan);

  // Debug di Serial
  Serial.print("Cahaya: ");
  Serial.print(cahaya);
  Serial.print(" | Hujan: ");
  Serial.println(hujan ? "Kering" : "Hujan");
}

void setup() {
  Serial.begin(115200);
  pinMode(RAIN_PIN, INPUT);

  // Connect ke WiFi dan Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Kirim data setiap 1 detik
  timer.setInterval(1000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
}
