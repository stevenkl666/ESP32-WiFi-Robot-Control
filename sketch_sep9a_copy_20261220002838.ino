#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ROBOT_RC";
const char* password = "12345678";

WebServer server(80);

#define IN1 25
#define IN2 26
#define IN3 27
#define IN4 14

unsigned long lastCommand = 0;

void stopRobot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveRobot(String direction) {
  lastCommand = millis();

  if (direction == "forward") {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }
  else if (direction == "backward") {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }
  else if (direction == "left") {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }
  else if (direction == "right") {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }
  else {
    stopRobot();
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopRobot();

  WiFi.softAP(ssid, password);

  server.on("/", []() {
    server.send(200, "text/html", R"rawliteral(
      <html>
      <meta name="viewport" content="width=device-width, initial-scale=1">
      <body style="text-align:center;font-family:Arial">
      <h2>ROBOT RC</h2>
      <p>Tekan dan tahan tombol untuk bergerak</p>
      <button ontouchstart="go('forward')" onmousedown="go('forward')" ontouchend="stop()" onmouseup="stop()">MAJU</button>
      <br><br>
      <button ontouchstart="go('left')" onmousedown="go('left')" ontouchend="stop()" onmouseup="stop()">KIRI</button>
      <button onclick="stop()">STOP</button>
      <button ontouchstart="go('right')" onmousedown="go('right')" ontouchend="stop()" onmouseup="stop()">KANAN</button>
      <br><br>
      <button ontouchstart="go('backward')" onmousedown="go('backward')" ontouchend="stop()" onmouseup="stop()">MUNDUR</button>
      <script>
      function go(d){fetch('/'+d)}
      function stop(){fetch('/stop')}
      </script>
      </body></html>
    )rawliteral");
  });

  server.on("/forward", [](){ moveRobot("forward"); server.send(200, "text/plain", "OK"); });
  server.on("/backward", [](){ moveRobot("backward"); server.send(200, "text/plain", "OK"); });
  server.on("/left", [](){ moveRobot("left"); server.send(200, "text/plain", "OK"); });
  server.on("/right", [](){ moveRobot("right"); server.send(200, "text/plain", "OK"); });
  server.on("/stop", [](){ stopRobot(); server.send(200, "text/plain", "STOP"); });

  server.begin();

  Serial.println("Robot RC siap!");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  server.handleClient();

  if (millis() - lastCommand > 1000) {
    stopRobot();
  }
}