// Import required libraries
#include <Arduino.h>
#include <ESP8266WiFi.h>

// might be needed later
//#include <Hash.h>
//#include <ESPAsyncTCP.h>
//#include <ESPAsyncWebServer.h>
//include <Adafruit_Sensor.h>
// #include <DHT.h>


//setting up the log in 
const char* ssid     = "Temp Monitor";
const char* password = "Morgan123";


void setup() {
  // put your setup code here, to run once:
  //This is the link between serial monitor. the baud rate (currently 9600) needs to match the serial monitor for them to talk
  Serial.begin(9600);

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

}

void loop() {
  // put your main code here, to run repeatedly:

// confirms the ESP-01 is connected
 Serial.println(" connected ");
 delay(10000);

}
