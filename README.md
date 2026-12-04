# esp32_led_oled_webserver

Berikut program lengkap ESP32 untuk mengendalikan 2 LED melalui Web Server dengan mode Access Point (AP) dan dilengkapi OLED 0.96 inci (I2C).

Fitur program:

- ESP32 membuat jaringan Wi-Fi sendiri (Access Point).
- Mengendalikan LED 1 melalui GPIO 26.
- Mengendalikan LED 2 melalui GPIO 27.
- LED dapat dinyalakan dan dimatikan melalui browser HP.
- OLED menampilkan alamat IP, status Wi-Fi, dan status kedua LED.
- Tampilan web dilengkapi tombol ON/OFF.

## 1. Rangkaian komponen

Koneksi ESP32 ke LED dan OLED

ESP32 I2C Scanner: Detect I2C Devices & Get Their Address\!



[coolplaydev.com](<https://coolplaydev.com/esp32-i2c-scanner?utm_source=chatgpt.com>)

| Komponen | Pin ESP32 |
| --- | --- |
| LED 1 (+) | GPIO 26 melalui resistor 220Ω |
| LED 1 (-) | GND |
| LED 2 (+) | GPIO 27 melalui resistor 220Ω |
| LED 2 (-) | GND |
| OLED VCC | 3.3V |
| OLED GND | GND |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |

ESP32 OLED Animation Guide — SSD1306 Wiring, WiFi & WebSerial (2026)

[oledanimationmaker.com](<https://www.oledanimationmaker.com/blog/esp32-oled-animation-guide.html?utm_source=chatgpt.com>)

<img width="736" height="526" alt="image" src="https://github.com/user-attachments/assets/1156fd4d-423c-4ccf-bf1b-2941a5216970" />


## 2. Library yang diperlukan

Install melalui Arduino IDE Library Manager:

1. Adafruit SSD1306
2. Adafruit GFX Library

Library `WiFi.h` dan `WebServer.h` sudah tersedia pada ESP32 Arduino Core.

## 3. Program lengkap ESP32

https://github.com/imamsholahudingmail/esp32_led_oled_webserver/blob/main/esp32_led_oled_webserver.ino

cpp

```cpp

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
  OLED_RESET
);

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
    subnet
  );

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
```

## 4. Cara menggunakan

Connecting to the Secure Wireless Network with an Android Phone or Tablet – Information Technology Services

1. Hubungkan HP ke Wi-Fi ESP32

- SSID: `ESP32_CONTROL`
- Password: `12345678`

<img width="360" height="800" alt="image" src="https://github.com/user-attachments/assets/b1116ec5-ce95-4cf2-8fb6-38c394e6ec46" />


2. Buka browser

Masukkan alamat:

`http://192.168.4.1`

<img width="360" height="800" alt="image" src="https://github.com/user-attachments/assets/5aecd989-5fc4-4de2-b969-439c2517a3e3" />


3. Kendalikan LED

Tekan tombol ON/OFF pada LED 1 atau LED 2. Status LED juga akan diperbarui pada OLED.

<img width="641" height="544" alt="image" src="https://github.com/user-attachments/assets/dae4fcda-a898-4a55-a3f1-8a25d06d7f9d" />


## 5. Tampilan OLED 0.96 inci

## ESP32 LED CONTROL
WiFi: CONNECTED
IP: 192.168.4.1
LED 1: ON
LED 2: OFF

Ilustrasi tampilan OLED ketika LED 1 menyala dan LED 2 mati.

Catatan penting:

- Alamat I2C OLED umumnya `0x3C`. Jika tidak terdeteksi, periksa alamat I2C modul.
- Program ini menggunakan OLED SSD1306 128 × 64.
- Gunakan resistor 220Ω atau 330Ω untuk masing-masing LED.
- Jika HP menampilkan peringatan bahwa Wi-Fi tidak memiliki internet, pilih tetap terhubung.
- ESP32 dan HP berkomunikasi secara lokal tanpa membutuhkan router atau internet.

Hasil akhirnya: ESP32 berfungsi sebagai Access Point sekaligus Web Server untuk mengontrol dua LED, sementara OLED menampilkan informasi koneksi dan status LED secara langsung.
