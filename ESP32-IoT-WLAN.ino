#include <WiFi.h>
#include <WebServer.h>
//variables
const char* ssid = "";
const char* password = "";
const char* code_confirm = "0000";
WebServer server(80);
#define P_LED_TEST 20
bool LED_TEST = false;
// Ruta raíz
void handleRoot() {
  server.send(200, "text/plain", "Dispositivo en línea!");
}
// Ruta de acciones con código de confirmación
void handleAction() {
  if (!server.hasArg("cmd") || !server.hasArg("code")) {
    server.send(400, "text/plain", "Faltan parámetros");
    return;
  }
  //rechazar solicitud
  String code = server.arg("code");
  if (code != code_confirm) {
    server.send(403, "text/plain", "Código incorrecto");
    return;
  }
  String cmd = server.arg("cmd");
  //aqui van los comandos y las variables
  if(cmd == "L_T") LED_TEST =! LED_TEST;
  server.send(200, "text/plain", "Comando recibido: " + cmd);
}

void setup() {
  Serial.begin(9600);
  pinMode(P_LED_TEST, OUTPUT);
  
  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConectado!");
  Serial.println(WiFi.localIP());
  server.on("/", handleRoot);
  server.on("/action", handleAction);
  server.begin();
}

void loop() {
  server.handleClient();
  digitalWrite(P_LED_TEST, LED_TEST ? HIGH : LOW);
}
