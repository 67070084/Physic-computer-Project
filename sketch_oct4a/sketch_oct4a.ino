#include <WiFiS3.h>
#include "webpage.h"

char ssid[] = "Muka_WiFi";
char pass[] = "13042505A";

WiFiServer server(80);

void setup() {
  Serial.begin(9600);
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("Connected to WiFi!");
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  WiFiClient client = server.available(); // ประกาศครั้งเดียว

  if(WiFi.status() != WL_CONNECTED){
    Serial.println("WiFi not connected");
  } else {
    Serial.println("WiFi connected!");
    Serial.println(WiFi.localIP());
  }
  delay(5000);

  if(client){ // ใช้ client เดียว
    String req = client.readStringUntil('\r');
    client.flush();

    client.println("HTTP/1.1 200 OK");
    client.println("Content-type:text/html");
    client.println();
    client.println(INDEX_HTML);  // ส่ง HTML จาก webpage.h
    client.stop();
  }
}