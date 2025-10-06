#include <WiFi.h>
 #include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>


const char* ssid = "CESJT";
const char* password = "itisjtsmg";


const int ledPin = 2; 

// Servidor Asíncrono 
AsyncWebServer server(80);


bool ledEncendido = true;

// HTML -> no cambia
const char pagina_template[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset='utf-8'>
  <title>Control LED</title>
  <style>
    body { background-color: red; text-align: center; padding-top: 50px; }
    .titulo { font-family: 'Courier', monospace; font-weight: bold; font-style: italic; font-size: 32px; color: white; }
    .boton { width: 120px; height: 60px; background-color: yellow; color: black; border: 2px solid black; border-radius: 10px; font-size: 18px; font-weight: bold; cursor: pointer; margin-top: 20px;}
  </style>
</head>
<body>
  <h1 class='titulo'>ENCENDIDO DE LED INTERNO</h1>
  <p><a href='/toggle'><button class='boton'>__BOTON_TEXTO__</button></a></p>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);

  // Conexión Wi-Fi
  Serial.println("Conectando a Wi-Fi...");
  WiFi.begin(ssid, password);

  int timeout = 40; // Aumenta el tiempo de espera
  while (WiFi.status() != WL_CONNECTED && timeout > 0) {
    delay(500);
    Serial.print(".");
    timeout--;
    Serial.println(WiFi.status()); // Imprime el estado de la conexión
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nFallo la conexión. Reiniciando...");
    delay(1000);
    ESP.restart();
  }

  Serial.println("\nWiFi conectado!");
  Serial.print("Dirección IP: http://");
  Serial.println(WiFi.localIP());

  // Iniciar servidor
  server.begin();

  // Definir rutas
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    String pagina = pagina_template;
    String textoBoton = ledEncendido ? "ON" : "OFF";
    pagina.replace("__BOTON_TEXTO__", textoBoton);
    request->send(200, "text/html", pagina);
  });

  server.on("/toggle", HTTP_GET, [](AsyncWebServerRequest *request) {
    digitalWrite(ledPin, ledEncendido);
    ledEncendido = !ledEncendido;
    request->redirect("/");
  });
}

void loop() {
  // Ya no necesitamos server.handleClient(). El servidor asíncrono
  // maneja las peticiones en segundo plano por su cuenta.
  // El loop ahora se dedica 100% a las tareas de hardware.


}