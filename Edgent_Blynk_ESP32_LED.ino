#define BLYNK_TEMPLATE_ID "TMPL6-UxlHnVF"
#define BLYNK_TEMPLATE_NAME "LED ESP32 2"
#define BLYNK_AUTH_TOKEN  "EZQ2AQACThDnAQ8lrKmt8fpcw5zMNX2b"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

#include <NTPClient.h>
#include <WiFiUdp.h>

#define LED_PIN 2

const char* ssid = "hdang";
const char* password = "khongphaidang";

int onHour = 10, onMinute = 15;
int offHour = 10, offMinute = 16;

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 7 * 3600);  // GMT+7

BLYNK_WRITE(V0) {
  int value = param.asInt();
  digitalWrite(LED_PIN, value ? HIGH : LOW);
}

BLYNK_WRITE(V1) { onHour = param.asInt(); }

BLYNK_WRITE(V2) { onMinute = param.asInt(); }

BLYNK_WRITE(V3) { offHour = param.asInt(); }

BLYNK_WRITE(V4) { offMinute = param.asInt(); }

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  timeClient.begin();
}

void loop() {
  Blynk.run();
  timeClient.update();

  int currentHour = timeClient.getHours();
  int currentMinute = timeClient.getMinutes();

  if (currentHour == onHour && currentMinute == onMinute) {
    digitalWrite(LED_PIN, HIGH);
    Blynk.virtualWrite(V0, 1);
    Serial.println("LED Auto ON");
  }

  if (currentHour == offHour && currentMinute == offMinute) {
    digitalWrite(LED_PIN, LOW);
    Blynk.virtualWrite(V0, 0);
    Serial.println("LED Auto OFF");
  }
}
