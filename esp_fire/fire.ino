#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>   

const char* ssid = "Enter you'r wifi here";      
const char* password = "Enter you'r passwoard here";   

WebServer server(80);

int buzzer = 4;

String phoneNumber = "Enter you'r phone here";   
String apiKey = "Enter you'r api here";   
String message = "Fire detected 🔥";

void sendWAMessage(String msg) {
  String url = "https://api.callmebot.com/whatsapp.php?phone="+ phoneNumber 
               + "&text=" + msg + "&apikey=" + apiKey;

  HTTPClient http;
  http.begin(url);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  int httpResponseCode = http.POST("");

  if (httpResponseCode == 200) {
    Serial.println("Message sent successfully");
  } else {
    Serial.print("Error sending the message, code: ");
    Serial.println(httpResponseCode);
  }

  http.end();
}

void handleFire() {
  server.send(200, "text/plain", "Fire detected!");
  
  digitalWrite(buzzer, HIGH);
  delay(2000);
  digitalWrite(buzzer, LOW);

  sendWAMessage(message);   
}

void setup() {
  Serial.begin(115200);
  pinMode(buzzer, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting...");
  }

  Serial.println("Connected to WiFi!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/fire", handleFire);
  server.begin();
}

void loop() {
  server.handleClient();
}