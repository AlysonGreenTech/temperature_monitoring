// Import required libraries
#include <Arduino.h>
#include <ESP8266WiFi.h>

// might be needed later
#include <Hash.h>
#include <ESPAsyncWebServer.h>
//include <Adafruit_Sensor.h>
// #include <DHT.h>


//setting up the log in 
const char* ssid     = "Temp Monitor";
const char* password = "Morgan123";

ESP8266WebServer server(80); // Port 80 for HTTP

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <title>My Bare Page</title>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
</head>
<body>
  <h1>Hello, world!</h1>
  <p>This is a bare bones HTML page.</p>
</body>
</html>)rawliteral";

void handleRoot() {
  server.send(200, "text/html", index_html);
}


void setup() {
  // put your setup code here, to run once:
  //This is the link between serial monitor. the baud rate (currently 9600) needs to match the serial monitor for them to talk
  Serial.begin(9600);

  server.on("/", handleRoot);
  
  Serial.print("Setting AP (Access Point)…");
  
  // sends SSID and asks for password
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
  
  // shows that the Access Point (ESP-01 Hotspot) is connected
  Serial.println("SoftAP started");
  Serial.println("SSID " + WiFi.softAPSSID());
  Serial.println("IP: " + WiFi.softAPIP().toString());
  // Print ESP8266 Local IP Address
  Serial.println(WiFi.localIP());
  // Start server
  server.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
//processes incoming requests
server.handleClient();
// confirms the ESP-01 is connected
 Serial.println(" connected ");
 delay(10000);

}
