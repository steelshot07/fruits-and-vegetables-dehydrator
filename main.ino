#include <WiFi.h>
#include <Wire.h>
#include "Adafruit_SHT31.h"

#define FAN1 4
#define FAN2 5

Adafruit_SHT31 sht1 = Adafruit_SHT31();
Adafruit_SHT31 sht2 = Adafruit_SHT31();

WiFiServer server(80);

float temp1 = 0, hum1 = 0;
float temp2 = 0, hum2 = 0;

unsigned long lastRead = 0;

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 47);

  pinMode(FAN1, OUTPUT);
  pinMode(FAN2, OUTPUT);

  digitalWrite(FAN1, HIGH);
  digitalWrite(FAN2, HIGH);

  if (!sht1.begin(0x44)) {
    Serial.println("Sensor 1 not found!");
  }

  if (!sht2.begin(0x45)) {
    Serial.println("Sensor 2 not found!");
  }

  WiFi.softAP("Dehydrator", "12345678");
  Serial.println(WiFi.softAPIP());

  server.begin();
}

void loop() {

  // ===== TRAY-WISE CONTROL =====
  if (millis() - lastRead > 2000) {
    lastRead = millis();

    hum1 = sht1.readHumidity();
    temp1 = sht1.readTemperature();

    hum2 = sht2.readHumidity();
    temp2 = sht2.readTemperature();

    Serial.println("---- TRAY DATA ----");

    Serial.print("Tray 1 -> ");
    Serial.print(temp1);
    Serial.print(" C | ");
    Serial.print(hum1);
    Serial.println(" %");

    Serial.print("Tray 2 -> ");
    Serial.print(temp2);
    Serial.print(" C | ");
    Serial.print(hum2);
    Serial.println(" %");

    // ===== FAN 1 CONTROL =====
    if (hum1 > 70) {
      digitalWrite(FAN1, LOW);   // ON
    } else {
      digitalWrite(FAN1, HIGH);  // OFF
    }

    // ===== FAN 2 CONTROL =====
    if (hum2 > 70) {
      digitalWrite(FAN2, LOW);   // ON
    } else {
      digitalWrite(FAN2, HIGH);  // OFF
    }
  }

  // ===== WEB SERVER =====
  WiFiClient client = server.available();

  if (client) {
    while (client.connected() && !client.available()) {
      delay(1);
    }

    client.readStringUntil('\r');

    client.println("HTTP/1.1 200 OK");
    client.println("Content-type:text/html");
    client.println("Connection: close");
    client.println();

    client.println("<html><body>");
    client.println("<h2>Tray-wise Monitoring</h2>");

    client.print("<p>Tray 1 Temp: ");
    client.print(temp1);
    client.println(" C</p>");

    client.print("<p>Tray 1 Humidity: ");
    client.print(hum1);
    client.println(" %</p>");

    client.print("<p>Tray 2 Temp: ");
    client.print(temp2);
    client.println(" C</p>");

    client.print("<p>Tray 2 Humidity: ");
    client.print(hum2);
    client.println(" %</p>");

    client.println("</body></html>");

    client.stop();
  }
}