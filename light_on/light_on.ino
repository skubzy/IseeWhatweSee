#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// Connect to phone hotspot
const char* ssid     = "Galaxy S10eab28";
const char* password = "ypqm6218";

// LED pin
const int LIGHT_PIN = D1;   // D1 on NodeMCU board

ESP8266WebServer server(80);
bool lightIsOn = false;

String buildPage(bool isOn) {
  String stateText = isOn ? "ON" : "OFF";

  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <title>ESP Light Control</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      text-align: center;
      margin-top: 40px;
    }
    h1 {
      font-size: 28px;
    }
    .state {
      font-size: 22px;
      margin: 20px;
    }
    .btn {
      display: inline-block;
      padding: 15px 30px;
      margin: 10px;
      font-size: 18px;
      text-decoration: none;
      border-radius: 6px;
      border: 1px solid #333333;
    }
    .on {
      background: #aaffaa;
    }
    .off {
      background: #ffaaaa;
    }
  </style>
</head>
<body>
  <h1>ESP Light Control</h1>
  <p class="state">Current state: )rawliteral";

  page += stateText;
  page += R"rawliteral(</p>
  <a class="btn on" href="/on">Turn light ON</a>
  <a class="btn off" href="/off">Turn light OFF</a>
</body>
</html>
)rawliteral";

  return page;
}

void handleRoot() {
  server.send(200, "text/html", buildPage(lightIsOn));
}

void handleOn() {
  digitalWrite(LIGHT_PIN, HIGH);
  lightIsOn = true;
  server.send(200, "text/html", buildPage(lightIsOn));
}

void handleOff() {
  digitalWrite(LIGHT_PIN, LOW);
  lightIsOn = false;
  server.send(200, "text/html", buildPage(lightIsOn));
}

void connectToWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < 40) { // about 20 seconds
    delay(500);
    Serial.print(".");
    retries++;
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Connected to hotspot");
    Serial.print("ESP IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("Failed to connect, will retry in loop");
  }
}

void setup() {
  pinMode(LIGHT_PIN, OUTPUT);
  digitalWrite(LIGHT_PIN, LOW);

  Serial.begin(115200);
  delay(1000);

  connectToWiFi();

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectToWiFi();
  }

  server.handleClient();
}
