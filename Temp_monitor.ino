// Import required libraries

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>



//setting up the log in 
const char* ssid     = "Temp Monitor";
const char* password = "Morgan123";

// this is the webserver
ESP8266WebServer server(80); // Port 80 for HTTP

//Website outline
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <title>Thermocouple Reading</title>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
</head>
<body>
  <h1>Live Feed Data Testing </h1>
  <p>Live variable: </p>
</body>
</html>)rawliteral";


float temperature = 76.5;

void handleRoot() {
  // This 
  String html = R"rawliteral(
  <html>
  <head>
    <script>
      function fetchTemp() {
        fetch('/temperature')
          .then(response => response.text())
          .then(data => {
            document.getElementById('temp').innerText = data + ' °C';
          });
      }
      setInterval(fetchTemp, 5000); // Update every 5 seconds
    </script>
  </head>
  <body>
    <h1>Live Temperature</h1>
    <p>Current temperature: <span id="temp">--</span></p>
  </body>
  </html>)rawliteral";

  server.send(200, "text/html", html);
}

void handleTemperature() {
  server.send(200, "text/plain", String(temperature));
}

void setup() {
  // put your setup code here, to run once:
  //This is the link between serial monitor. the baud rate (currently 9600) needs to match the serial monitor for them to talk
  Serial.begin(1152000);
  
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
 
 
temperature = random(200,300)/10.0; 
 delay(10000);
}
