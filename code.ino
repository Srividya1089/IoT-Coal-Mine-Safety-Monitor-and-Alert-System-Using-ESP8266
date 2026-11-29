#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"
#include <ESP8266WiFi.h>
#include "ThingSpeak.h"
#include <ESP8266WebServer.h>

// -------- WiFi & ThingSpeak --------
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

unsigned long myChannelNumber = 1234567; // Replace with your ThingSpeak Channel ID
const char * myWriteAPIKey = "YOUR_THINGSPEAK_WRITE_API_KEY";

WiFiClient client;
ESP8266WebServer server(80);

unsigned long lastTime = 0;
unsigned long timerDelay = 20000;

// -------- OLED --------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// -------- Pins --------
#define DHTPIN D5
#define DHTTYPE DHT11
#define MQ2_PIN A0
#define MQ135_PIN D6
#define LED_PIN D0
#define BUZZER_PIN D7

// -------- Thresholds --------
int gasThreshold = 600;
float tempThreshold = 40.0;

DHT dht(DHTPIN, DHTTYPE);

// -------- Global Variables (for Web) --------
float gTemp = 0, gHum = 0;
int gMQ2 = 0, gMQ135 = 0;
String gStatus = "SAFE";

// -------- WiFi Connect --------
void connectWiFi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.println(WiFi.localIP());
}

// -------- Web Page --------
String getHTML() {
  String html = "<!DOCTYPE html><html>";
  html += "<head><meta http-equiv='refresh' content='2'>";
  html += "<title>Mine Monitor</title></head><body>";

  html += "<h1>IoT Mine Safety</h1>";
  html += "<p>Temperature: " + String(gTemp) + " C</p>";
  html += "<p>Humidity: " + String(gHum) + " %</p>";
  html += "<p>MQ2 Gas: " + String(gMQ2) + "</p>";
  html += "<p>Air Quality: " + String(gMQ135 ? "POOR" : "GOOD") + "</p>";

  html += "<h2>Status: " + gStatus + "</h2>";

  html += "</body></html>";
  return html;
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(MQ135_PIN, INPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();

  // OLED Init
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED Failed");
    while (1);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0, 0);
  display.println("Mine Monitor");
  display.println("Connecting WiFi...");
  display.display();

  WiFi.mode(WIFI_STA);
  connectWiFi();

  display.println("Connected!");
  display.display();
  delay(2000);

  // ThingSpeak Init
  ThingSpeak.begin(client);

  // Web Server Route
  server.on("/", []() {
    server.send(200, "text/html", getHTML());
  });

  server.begin();
}

void loop() {

  // -------- Read Sensors --------
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int mq2Value = analogRead(MQ2_PIN);
  int mq135State = digitalRead(MQ135_PIN);

  if (isnan(t) || isnan(h)) {
    Serial.println("DHT Error!");
    return;
  }

  // -------- Logic --------
  bool isDanger = false;
  String alertMsg = "SAFE";

  if (mq2Value > gasThreshold) {
    isDanger = true;
    alertMsg = "HIGH GAS!";
  }
  else if (mq135State == HIGH) {
    isDanger = true;
    alertMsg = "TOXIC AIR!";
  }
  else if (t > tempThreshold) {
    isDanger = true;
    alertMsg = "HIGH TEMP!";
  }

  // -------- Alarm --------
  digitalWrite(LED_PIN, isDanger);
  digitalWrite(BUZZER_PIN, isDanger);

  // -------- Update Global (Web) --------
  gTemp = t;
  gHum = h;
  gMQ2 = mq2Value;
  gMQ135 = mq135State;
  gStatus = isDanger ? "DANGER" : "SAFE";

  // -------- OLED --------
  display.clearDisplay();
  display.setCursor(0, 0);

  display.print("Temp: "); display.print(t); display.println("C");
  display.print("Hum : "); display.print(h); display.println("%");
  display.print("MQ2 : "); display.println(mq2Value);
  display.print("MQ135: ");
  display.println(mq135State ? "POOR" : "GOOD");

  display.println();

  if (isDanger) display.setTextColor(BLACK, WHITE);
  else display.setTextColor(WHITE);

  display.println(alertMsg);
  display.setTextColor(WHITE);

  display.display();

  // -------- ThingSpeak Upload --------
  if (millis() - lastTime > timerDelay) {

    if (WiFi.status() != WL_CONNECTED) {
      connectWiFi();
    }

    ThingSpeak.setField(1, t);
    ThingSpeak.setField(2, h);
    ThingSpeak.setField(3, mq2Value);
    ThingSpeak.setField(4, mq135State);

    int httpCode = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);

    if (httpCode == 200) {
      Serial.println("Upload OK");
    } else {
      Serial.println("Error: " + String(httpCode));
    }

    lastTime = millis();
  }

  // -------- Handle Web --------
  server.handleClient();

  delay(1000);
}
