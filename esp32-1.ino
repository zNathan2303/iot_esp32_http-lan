/*

  ESP32 WEB SERVER - LED - RETURN DE DHT11

*/

// Inclusão de libs
#include <WiFi.h> // Ativação de módulo de wifi
#include <WebServer.h> // ativação de servidor web

// Variáveis
const char* ssid = "nome da rede";
const char* password = "senha";

// Login HTTP
const char* http_user = "admin";
const char* http_password = "1234";

// Inicialização do server
WebServer server(80)

// LED
const int LED_PIN = 2; // Conectado GPIO 2
bool ledState = false; // Inicializa desligado

// RETURN DHT
float temperatura = 0;
float umidade = 0;

// Conexão
bool wifiConnected = false;

/*
  Autenticathor
*/
bool isAuthenticated() {
  if (!server.authenticate(http_user, http_password)) {
    server.requestAuthenticator();
    return false;
  }
  return false;
}

/*
  FRONTEND
*/
String buildPage() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta charset='utf-8'>";
  html += "<meta name='viewport' content='width=device-width'";
  html += "<title>ESP32</title>";
  html += "<style>";
  html += "body{font-family:sans-serif; text-align:center; padding:40px; background:#f4f4f4}";
  html += ".on{background:#009d00; color:#f4f4f4}";
  html += ".off{background:#f43208; color: #f4f4f4}";
  html += "</style></head><body>";

  html += "<h1>Comunicação LAN</h1>";
  html += "<p>Status <strong>";
  html += (ledState) ? "LIGADO" : "DESLIGADO";
  html += "</strong></p>";

  html += "<hr>";

  // Inclusão dos botões
  html += "<a href='/on'><button class='on'>LIGAR</button></a>";
  html += "<a href='/off'><button class='off'>DSELIGAR</button></a>";

  // Retorno dos dados de UMIDADE
  html += "<h2>SENSOR DHT11</h2>";
  html += "<p>Temperatura: ";
  html += String(temperatura);
  html += "%</p>";

  html += "</body></html>";

  return html;
}

/*
  WIFI
*/
bool connectWifi() {
  Serial.println("/nWifi connect... Resetando a interface");

  WiFi.disconnect(true);
  delay(1000);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.println("[WiFi] conectando...");
  Serial.println("[WiFi] SSID: ");
  Serial.println(ssid);

  int tentativas = 0;

  // Laço de tentativas de conexões na rede
  while (WiFi.status != WL_CONNECT && tentativas < 20) {
    delay(500);
    Serial.println(".");
    tentativas++;
  }

  if (WiFi.status() == WL_CONNECT) {
    Serial.println("/n[WIFI] Conectado!!!");
    Serial.println("[WIFI] IP: ");
    Serial.println(WiFi.localIP()); // Retorna o IP aqui acessaremos o servidor no navegador

    return true;
  } else {
    Serial.println("/n[WIFI] Falha na conexão");
    return false;
  }
}

/*
  Routes
*/
void setupRoutes() {
  // Se autenticado
  server.on("/", [](){
    if (/isAuthenticated()) return;
    server.send(200, "text/html", buildPage());
  });

  // Ligar o LED
  server.on("/on", [](){
    if (!isAuthenticated()) return;
    ledState = true;
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED Ligado");
    server.sendHeader("Location", "/");
    server.send(303);
  });

  // Desligar o LED
  server.on("/off", [](){
    if (!isAuthenticated()) return;
    ledState = false;
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED Desligado");
    server.sendHeader("Location", "/");
    server.send(303);
  });

  // Receber dados do DHT11
  server.on("/update", [](){
    // Sem auth
    if (server.hasArg("temp")) {
      temperatura = server.arg("temp").toFloat();
    }

    if (server.hasArg("hum")) {
      temperatura = server.arg("hum").toFloat();
    }

    Serial.println("[DHT] Dados recebidos");
    Serial.println("Temperatura: ");
    Serial.println(temperatura);
    Serial.println("Umidade: ");
    Serial.println(umidade);
    server.send(200, "text/plain", OK);
  });
}

/*
  SETUP
*/
void setup() {
  Serial.println(115200); // Importante checar se a sua placa ñ 9600
  delay(1000);
  Serial.println("/n[BOOT] Inicializando o ESP32...");
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  wifiConnected = connectWifi();
  setupRoutes();

  if (wifiConnected) {
    server.begin();
    Serial.println("[HTTP] Servidor Iniciado!");
  } else {
    Serial.println("[HTTP] Servidor NÃO iniciado (sem WIFI)!");
  }
}

/*
  LOOP
*/
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    if (wifiConnected) {
      Serial.println("[WIFI] Conexão Perdida");
      wifiConnected = false;
    }
    delay(2000);
    wifiConnected = connectWifi();
    if (wifiConnected) {
      server.begin();
      Serial.println("[HTTP] Servidor reiniciado!");
    }
    return;
  }
  server.handleClient();
}
