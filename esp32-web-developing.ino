#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED size
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Create display
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// WiFi
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

// Web server
WebServer server(80);

// ----------- EXPRESSIONS -----------

void faceHappy() {
  display.clearDisplay();
  display.drawCircle(64, 32, 30, WHITE);
  display.fillCircle(50, 24, 3, WHITE);
  display.fillCircle(78, 24, 3, WHITE);
  display.fillCircle(64, 45, 8, WHITE);
  display.display();
}

void faceSad() {
  display.clearDisplay();
  display.drawCircle(64, 32, 30, WHITE);
  display.fillCircle(50, 24, 3, WHITE);
  display.fillCircle(78, 24, 3, WHITE);
  display.drawCircle(64, 50, 8, WHITE);
  display.display();
}

void faceNeutral() {
  display.clearDisplay();
  display.drawCircle(64, 32, 30, WHITE);
  display.fillCircle(50, 24, 3, WHITE);
  display.fillCircle(78, 24, 3, WHITE);
  display.drawLine(50, 45, 78, 45, WHITE);
  display.display();
}

void faceSurprise() {
  display.clearDisplay();
  display.drawCircle(64, 32, 30, WHITE);
  display.fillCircle(50, 24, 3, WHITE);
  display.fillCircle(78, 24, 3, WHITE);
  display.drawCircle(64, 45, 6, WHITE);
  display.display();
}

// ----------- WEB PAGE -----------

void handleHome() {
  String html = R"rawliteral(
  <html>
  <head>
    <title>Expression Bot</title>
  </head>
  <body style="text-align:center; background:black; color:white;">
    <h1>Expression Bot</h1>
    <button onclick="fetch('/happy')">😊 Happy</button><br><br>
    <button onclick="fetch('/sad')">😢 Sad</button><br><br>
    <button onclick="fetch('/neutral')">😐 Neutral</button><br><br>
    <button onclick="fetch('/surprise')">😲 Surprise</button>
  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

// ----------- ROUTES -----------

void setupRoutes() {
  server.on("/", handleHome);

  server.on("/happy", []() {
    faceHappy();
    server.send(200, "text/plain", "OK");
  });

  server.on("/sad", []() {
    faceSad();
    server.send(200, "text/plain", "OK");
  });

  server.on("/neutral", []() {
    faceNeutral();
    server.send(200, "text/plain", "OK");
  });

  server.on("/surprise", []() {
    faceSurprise();
    server.send(200, "text/plain", "OK");
  });
}

// ----------- SETUP -----------

void setup() {
  Serial.begin(115200);

  // Start OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED failed");
    while (true);
  }

  display.clearDisplay();
  display.display();

  // Connect WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // Start server
  setupRoutes();
  server.begin();
}

// ----------- LOOP -----------

void loop() {
  server.handleClient();
}