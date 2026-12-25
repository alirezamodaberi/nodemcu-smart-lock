#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
const char* ssid = "AA";
const char* pass = "0123456789";
ESP8266WebServer server(80);
IPAddress local_IP(192, 168, 43, 58);
IPAddress gatway(192, 168, 1, 1);
IPAddress subnet(255, 255, 0, 0);
void setup() {
  WiFi.disconnect();
  pinMode(D3, OUTPUT);
  Serial.begin(9600);
  WiFi.begin(ssid, pass);
  WiFi.config(local_IP, gatway, subnet);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println("");
  Serial.println(WiFi.localIP());
  server.begin();
  server.on("/", Home);
  server.on("/OPEN", a);
  server.on("/CLOSE", b);
}

void a() {
  digitalWrite(D3, 0);
  server.send(204, "");
}
void b() {
  digitalWrite(D3, 1);
  server.send(204, "");
}
void Home() {
  String main = "<!DOCTYPE html><html><head><title>a</title></head><body><a href=\"/OPEN\">open door</a><br><a href=\"/CLOSE\">close dorr</a><br><a href=\"/1\">1</a><br><a href=\"/2\">2</a><br><a href=\"/3\">3</a><br><a href=\"/4\">4</a><br><a href=\"/5\">5</a><br><a href=\"/6\">6</a><br><a href=\"/7\">7</a><br><a href=\"/8\">8</a><br><a href=\"/9\">9</a><br><a href=\"/10\">10</a><br><a href=\"/11\">11</a></body></html>";
  server.send(200, "text/html", main);
}
void loop() {
  server.handleClient();
}
