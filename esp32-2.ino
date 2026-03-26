/*
  DHT11
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

// DHT
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// Conexão de WIFI
const char* ssid = "nome da rede";
const char* password = "senha";

// IP Server
const char* serverIP = "192.168.1.0"; // Altera o IP conforme o 1° circuito

// Controle de canal
unsigned long lastSend = 0;
const long interval = 5000; // 5 segundos

bool wifiConnected = false;

/*
  WIFI
*/
bool connectWifi() {
  Serial.println("\n[WIFI] Resetando a interface...");
  WiFi.disconnect(true);
  delay(1000);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.println("[WiFi] conectando...");
  Serial.println("[WiFi] SSID: ");
  Serial.println(ssid);

  int tentativas = 0;
  while (WiFi.status != WL_CONNECT && tentativas < 20) {
    delay(500);
    Serial.println(".");
    tentativas++;
  }

  if (WiFi.status() == WL_CONNECT) {
    Serial.println("\n[WIFI] Conectado!!!");
    Serial.println("[WIFI]: ");
    Serial.println(WiFi.localIP());

    return true;
  } else {
    Serial.println("\n[WIFI] Falha na conexão");
    return false;
  }
}

/*
  Envio HTTP
*/
void sendData(float temp, float hum) {

  HTTPClient http;

  String url = "http://" + String(serverIP) +
              "/update?temp=" + String(temp,1) +
              "&hum" + String(hum,1);

  Serial.println("[HTTP] Enviando: ");
  Serial.println(url);
  http.begin(url);
  http.setTimeout(3000); // 3 segundos

  int httpCode = http.GET();
  if (httpCode > 0) {
    Serial.println("[HTTP] Resposta: ");
    Serial.println(payload);
  } else {
    Serial.println("[HTTP] ERROR: ");
    Serial.println(httpCode);
  }
  http.end();

}
