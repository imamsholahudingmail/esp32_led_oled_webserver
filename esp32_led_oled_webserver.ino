
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ===============================
// KONFIGURASI OLED
// ===============================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

#define OLED_SDA 21
#define OLED_SCL 22

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET);

// ===============================
// KONFIGURASI LED
// ===============================
#define LED1 26
#define LED2 27

bool statusLED1 = false;
bool statusLED2 = false;

// ===============================
// WIFI ACCESS POINT
// ===============================
const char* ssid = "ESP32_CONTROL";
const char* password = "12345678";

IPAddress local_IP(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

// ===============================
// WEB SERVER
// ===============================
WebServer server(80);

// ===============================
// TAMPILAN OLED
// ===============================
void updateOLED() {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("ESP32 LED CONTROL");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  display.setCursor(0, 18);
  display.print("WiFi: ");
  display.println("CONNECTED");

  display.setCursor(0, 30);
  display.print("IP: ");
  display.println(WiFi.softAPIP());

  display.setCursor(0, 42);
  display.print("LED 1: ");
  display.println(statusLED1 ? "ON" : "OFF");

  display.setCursor(0, 54);
  display.print("LED 2: ");
  display.println(statusLED2 ? "ON" : "OFF");

  display.display();
}

// ===============================
// HALAMAN WEB
// ===============================
void handleRoot() {

  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1">

    <title>ESP32 LED CONTROL</title>

    <style>
      body {
        font-family: Arial;
        background: #101827;
        color: white;
        text-align: center;
        margin: 0;
        padding: 20px;
      }

      .container {
        max-width: 400px;
        margin: auto;
      }

      .card {
        background: #1e293b;
        padding: 20px;
        margin: 20px 0;
        border-radius: 15px;
      }

      button {
        width: 110px;
        padding: 13px;
        border: none;
        border-radius: 8px;
        color: white;
        font-size: 16px;
        margin: 5px;
        cursor: pointer;
      }

      .on {
        background: #16a34a;
      }

      .off {
        background: #dc2626;
      }

      .status {
        font-size: 20px;
        font-weight: bold;
      }
    </style>
  </head>

  <body>

    <div class="container">

      <h2>ESP32 WEB CONTROL</h2>
      <p>Kontrol Dua LED Melalui WiFi</p>

      <div class="card">
        <h3>LED 1 - GPIO 26</h3>

        <p class="status" id="led1">OFF</p>

        <button class="on"
          onclick="controlLED('led1','on')">
          ON
        </button>

        <button class="off"
          onclick="controlLED('led1','off')">
          OFF
        </button>
      </div>

      <div class="card">
        <h3>LED 2 - GPIO 27</h3>

        <p class="status" id="led2">OFF</p>

        <button class="on"
          onclick="controlLED('led2','on')">
          ON
        </button>

        <button class="off"
          onclick="controlLED('led2','off')">
          OFF
        </button>
      </div>

      <p>ESP32 ACCESS POINT</p>

    </div>

    <script>

      function controlLED(led, state) {

        fetch('/' + led + '/' + state)
          .then(response => response.text())
          .then(data => {
            updateStatus();
          });
      }

      function updateStatus() {

        fetch('/status')
          .then(response => response.json())
          .then(data => {

            document.getElementById('led1').innerHTML =
              data.led1 ? 'ON' : 'OFF';

            document.getElementById('led2').innerHTML =
              data.led2 ? 'ON' : 'OFF';

          });
      }

      setInterval(updateStatus, 1000);

      updateStatus();

    </script>

  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

// ===============================
// KONTROL LED 1
// ===============================
void handleLED1On() {

  statusLED1 = true;
  digitalWrite(LED1, HIGH);

  updateOLED();

  server.send(200, "text/plain", "LED 1 ON");
}

void handleLED1Off() {

  statusLED1 = false;
  digitalWrite(LED1, LOW);

  updateOLED();

  server.send(200, "text/plain", "LED 1 OFF");
}

// ===============================
// KONTROL LED 2
// ===============================
void handleLED2On() {

  statusLED2 = true;
  digitalWrite(LED2, HIGH);

  updateOLED();

  server.send(200, "text/plain", "LED 2 ON");
}

void handleLED2Off() {

  statusLED2 = false;
  digitalWrite(LED2, LOW);

  updateOLED();

  server.send(200, "text/plain", "LED 2 OFF");
}

// ===============================
// STATUS LED
// ===============================
void handleStatus() {

  String json = "{";
  json += "\"led1\":";
  json += (statusLED1 ? "true" : "false");
  json += ",";
  json += "\"led2\":";
  json += (statusLED2 ? "true" : "false");
  json += "}";

  server.send(200, "application/json", json);
}

// ===============================
// SETUP
// ===============================
void setup() {

  Serial.begin(115200);

  // Konfigurasi LED
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);

  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);

  // Inisialisasi OLED
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C)) {

    Serial.println("OLED tidak ditemukan!");
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("ESP32 STARTING...");
  display.display();

  // Konfigurasi Access Point
  WiFi.mode(WIFI_AP);

  WiFi.softAPConfig(
    local_IP,
    gateway,
    subnet);

  WiFi.softAP(ssid, password);

  Serial.println("Access Point Aktif");
  Serial.print("SSID: ");
  Serial.println(ssid);

  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  // Routing Web Server
  server.on("/", handleRoot);

  server.on("/led1/on", handleLED1On);
  server.on("/led1/off", handleLED1Off);

  server.on("/led2/on", handleLED2On);
  server.on("/led2/off", handleLED2Off);

  server.on("/status", handleStatus);

  server.begin();

  updateOLED();

  Serial.println("Web Server Aktif!");
}

// ===============================
// LOOP
// ===============================
void loop() {

  server.handleClient();
}
