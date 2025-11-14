#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// Créer un point d’accès WiFi
const char* ssid = "D1Mini-AP";
const char* password = "12345678"; // min 8 caractères

// Définition des LEDs
const int led1 = D4; // LED interne = GPIO2
const int led2 = D5; // LED externe = GPIO0

// Créer un serveur web
ESP8266WebServer server(80);

// Page HTML avec 2 boutons
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
  <head>
    <title>D1 Mini 2 LEDs</title>
    <meta name="viewport" content="width=device-width, initial-scale=1" charset= "UTF-8">
    <style>
      body { font-family: Arial; text-align: center; padding-top: 30px; }
      .button {
        padding: 12px 24px;
        font-size: 22px;
        color: #fff;
        background-color: #2f4468;
        border: none;
        border-radius: 6px;
        margin: 10px;
        cursor: pointer;
        box-shadow: 0 6px #999;
      }
      .button:active {
        background-color: #1f2e45;
        box-shadow: 0 4px #666;
        transform: translateY(2px);
      }
    </style>
  </head>
  <body>
    <h1>Contrôle de 2 LEDs</h1>

    <h2>LED 1</h2>
    <button class="button"
      onmousedown="toggle('led1/on')"
      onmouseup="toggle('led1/off')"
      ontouchstart="toggle('led1/on')"
      ontouchend="toggle('led1/off')">LED 1 PUSH</button>

    <h2>LED 2</h2>
    <button class="button"
      onmousedown="toggle('led2/on')"
      onmouseup="toggle('led2/off')"
      ontouchstart="toggle('led2/on')"
      ontouchend="toggle('led2/off')">LED 2 PUSH</button>

    <script>
      function toggle(action) {
        var xhr = new XMLHttpRequest();
        xhr.open("GET", "/" + action, true);
        xhr.send();
      }
    </script>
  </body>
</html>)rawliteral";

void handleRoot() {
  server.send(200, "text/html", index_html);
}

// Gestion LED1
void handleLed1On() {
  digitalWrite(led1, HIGH);
  server.send(200, "text/plain", "LED 1 ON");
}
void handleLed1Off() {
  digitalWrite(led1, LOW);
  server.send(200, "text/plain", "LED 1 OFF");
}

// Gestion LED2
void handleLed2On() {
  digitalWrite(led2, HIGH);
  server.send(200, "text/plain", "LED 2 ON");
}
void handleLed2Off() {
  digitalWrite(led2, LOW);
  server.send(200, "text/plain", "LED 2 OFF");
}

void setup() {
  Serial.begin(115200);

  // Démarre le point d’accès
  WiFi.softAP(ssid, password);
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);

  // Routes
  server.on("/", handleRoot);
  server.on("/led1/on", handleLed1On);
  server.on("/led1/off", handleLed1Off);
  server.on("/led2/on", handleLed2On);
  server.on("/led2/off", handleLed2Off);

  server.begin();
  Serial.println("Serveur web démarré.");
}

void loop() {
  server.handleClient(); 
}
