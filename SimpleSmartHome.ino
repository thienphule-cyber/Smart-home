// 3 colors LED
const int RED_PIN = 9;
const int YELLOW_PIN = 10;
const int GREEN_PIN = 11;
int redBrightness = 0;
int yellowBrightness = 0;
int greenBrightness = 0;

// Servo motor as door
#include <Servo.h>
int doorAngle = 0;
Servo doorServo;
const int SERVO_PIN = 8;

// Web interface for controlling
#include <WiFiS3.h>
#include <WebServer.h>

//Configure a web server running on the Arduino system using the port 80
WebServer server(80);

void setup(){
 // Initial 3 LED as Output
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  
 // Initialise serial communication at 9600 baud rate
  Serial.begin(9600);
  
  // Configure door open or close through servo motor
  doorServo.attach(SERVO_PIN);
  doorServo.write(0); // The initial state is closing
  
  // Connecting WiFi for the Arduino to become a node in the LAN network
  // Connecting the Arduino to the WiFi router
  WiFi.beginAP("SmartHomeAP", "12345678");
 
  Serial.println("Access Point Started");
  Serial.println("AP IP address: ");
  Serial.println(WiFi.localIP());

  // Register web routes for the Arduino activating the function when using the URL
  server.on("/", handleRoot);
  // Red LED
  server.on("/led/red/on", handleREDLED);
  server.on("/led/red/off", handleREDLED);
  server.on("/brightness/red", handleREDLED);
  // Yellow LED
  server.on("/led/yellow/on", handleYELLOWLED);
  server.on("/led/yellow/off", handleYELLOWLED);
  server.on("/brightness/yellow", handleYELLOWLED);
  // Green LED
  server.on("/led/green/on", handleGREENLED);
  server.on("/led/green/off", handleGREENLED);
  server.on("/brightness/green", handleGREENLED);
  // Door
  server.on("/door/open", handleDoor);
  server.on("/door/close", handleDoor);

  // Server start working based on HTTP request
  server.begin();
}

// Function for controlling the systes through the HTTP web interface
void handleRoot(){
  // Initialise html variable to start the website
  String html = "<!DOCTYPE html><html>";

  // Create the header of the website
  html += "<head><meta charset='UTF-8'>";
  html += "<title>SmartHome</title></head>";

// Create the main body of the website
html += "<body>";

// Main heading name
html += "<h1>SMART HOME CONTROL</h1>";

// Controlling LED area
html += "<h2>LED Control</h2>";

// Turn on red LED
html += "<a href='/led/red/on'>Red ON</a><br>";
// Turn off red LED
html += "<a href='/led/red/off'>Red OFF</a><br>";

// Turn on yellow LED
html += "<a href='/led/yellow/on'>Yellow ON</a><br>";
// Turn off yellow LED
html += "<a href='/led/yellow/off'>Yellow OFF</a><br>";

// Turn on green LED
html += "<a href='/led/green/on'>Green ON</a><br>";
// Turn off green LED
html += "<a href='/led/green/off'>Green OFF</a><br>";

// Adjusting LED brightness area
html += "<h2>Brightness</h2>";

// Adjusting red LED brightness
html += "<p>Red</p>";
html += "<input type='range' min = '0' max = '255' ";
html += "oninput=\"fetch('/brightness/red?value=' + this.value)\">";

// Adjusting yellow LED brightness
html += "<p>Yellow</p>";
html += "<input type='range' min = '0' max = '255' ";
html += "oninput=\"fetch('/brightness/yellow?value=' + this.value)\">";

// Adjusting green LED brightness
html += "<p>Green</p>";
html += "<input type='range' min = '0' max = '255' ";
html += "oninput=\"fetch('/brightness/green?value=' + this.value)\">";

// Door Control area
html += "<h2> Door Control</h2>";
// Opening door function interface
html += "<a href = '/door/open'>Open Door</a><br>";
// Closing door function interface
html += "<a href = '/door/close'>Close Door</a><br>";

// Closing HTML
html += "</body></html>";

// Sending data to browser
server.send(200, "text/html", html);
}

// Function for controlling LED through web interface
void processLED(int pin, int brightness){
  // Limit the boundary condition of brightness value is from 0 to 255
  brightness = constrain(brightness, 0, 255);
  analogWrite(pin, brightness);
}

// Functions for controlling red LED
void handleREDLED(){
  // Condition to check whether there is a "value" parameter in the HTTP request or not
  if(server.hasArg("value")){
    int value = server.arg("value").toInt();
    processLED(RED_PIN, value);
    server.send(200, "text/plain", "OK");
    return;
  }
  // Assign the link from HTTP request into path variable
  String path = server.uri();
  if(path.endsWith("/on")){
    processLED(RED_PIN, 255);
  }
  else if(path.endsWith("/off")){
    processLED(RED_PIN, 0);
  }
  // Back to "/" after solving the request
  server.sendHeader("Location", "/");
  // Announcement that finish previous request and ready moving to the next one
  server.send(303);
}
     
     // Functions for controlling yellow LED
void handleYELLOWLED(){
  // Condition to check whether there is a "value" parameter in the HTTP request or not
  if(server.hasArg("value")){
    int value = server.arg("value").toInt();
    processLED(YELLOW_PIN, value);
    server.send(200, "text/plain", "OK");
    return;
  }
    // Assign the link from HTTP request into path variable
  String path = server.uri();
  if(path.endsWith("/on")){
    processLED(YELLOW_PIN, 255);
  }
  else if(path.endsWith("/off")){
    processLED(YELLOW_PIN, 0);
  }
// Back to the "/" after solving the request
  server.sendHeader("Location", "/");
  // Announcement that finish previous request and ready moving to the next one
  server.send(303);
}
     
     // Functions for controlling green LED
void handleGREENLED(){
  // Condition to check whether there is a "value" parameter in the HTTP request or not
  if(server.hasArg("value")){
    int value = server.arg("value").toInt();
    processLED(GREEN_PIN, value);
    server.send(200, "text/plain", "OK");
    return;
  }
    // Assign the link from HTTP request into path variable
  String path = server.uri();
  if(path.endsWith("/on")){
    processLED(GREEN_PIN, 255);
  }
  else if(path.endsWith("/off")){
    processLED(GREEN_PIN, 0);
  }
// Back to the "/" after solving the request
  server.sendHeader("Location", "/");
  // Announcement that finish previous request and ready moving to the next one
  server.send(303);
}
     
// Door Control
     void handleDoor(){
        // Assign the link from HTTP request into path variable
       String path = server.uri();
       if(path.endsWith("/open")){
        doorServo.write(90);
        doorAngle = 90;
       }
       else if(path.endsWith("/close")){
        doorServo.write(0);
        doorAngle = 0;
       }
// Adding HTTP headers
server.sendHeader("Location", "/");
// Temporary sending request
server.send(303);
     }

void loop(){
  // Solving all HTTP requests from the browser
  server.handleClient();
}
