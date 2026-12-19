
#include <WiFi.h>
#include <WebServer.h>
#include <AccelStepper.h>

// ---------------- Wi-Fi Settings ----------------
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// ---------------- ULN2003 Connections ----------------
#define IN1 16
#define IN2 17
#define IN3 18
#define IN4 19

// 28BYJ-48 approximate half-step count per output revolution
const float STEPS_PER_REVOLUTION = 4096.0;

// AccelStepper sequence for 28BYJ-48 + ULN2003
AccelStepper stepper(
  AccelStepper::HALF4WIRE,
  IN1, IN3, IN2, IN4
);

WebServer server(80);

// ---------------- Motor Settings ----------------
float requestedSpeed = 300.0;
const float MAX_ALLOWED_SPEED = 600.0;
const float MIN_ALLOWED_SPEED = 50.0;
const float ACCELERATION = 200.0;

// ---------------- Dashboard ----------------
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Stepper Control</title>

<style>
body {
  background:#101820;
  color:white;
  font-family:Arial,sans-serif;
  text-align:center;
  padding:15px;
}
.container {
  max-width:460px;
  margin:auto;
  background:#1e2b38;
  padding:20px;
  border-radius:15px;
}
h2 { color:#ff4545; }
.card {
  background:#263c50;
  padding:16px;
  margin:14px 0;
  border-radius:12px;
}
input,select,button {
  padding:12px;
  margin:7px;
  border-radius:8px;
  border:0;
  font-size:16px;
}
input[type=number] { width:110px; }
input[type=range] { width:85%; }
button {
  background:#1769aa;
  color:white;
}
.stop { background:#d62828; }
.zero { background:#16834b; }
.value {
  color:#42d9ff;
  font-size:22px;
  font-weight:bold;
}
.footer {
  color:#aaa;
  font-size:13px;
  margin-top:20px;
}
</style>
</head>

<body>
<div class="container">

<h2>RAJAN ROBOTICS</h2>
<h3>Wi-Fi Stepper Motor Control</h3>

<div class="card">
  <h3>Motor Position</h3>
  <div class="value" id="position">0°</div>
  <p id="motorStatus">Ready</p>
</div>

<div class="card">
  <h3>Movement Angle</h3>
  <input type="number" id="angle"
         min="1" max="360" value="90">
  <p>
    <button onclick="setDirection('cw')">CLOCKWISE</button>
    <button onclick="setDirection('ccw')">ANTICLOCKWISE</button>
  </p>
</div>

<div class="card">
  <h3>Speed</h3>
  <input type="range" id="speed"
         min="50" max="600" value="300"
         oninput="speedValue.innerText=this.value">
  <p><span id="speedValue">300</span> steps/sec</p>
</div>

<div class="card">
  <button onclick="moveMotor()">MOVE MOTOR</button>
  <button class="zero" onclick="sendCommand('/zero')">
    RETURN TO ZERO
  </button>
  <button class="stop" onclick="sendCommand('/stop')">
    STOP MOTOR
  </button>
</div>

<p id="message">Ready to control</p>

<div class="footer">
Vision to Reality<br>
Rajan Robotics
</div>
</div>

<script>
let direction = 'cw';

function setDirection(value) {
  direction = value;
}

async function sendCommand(path) {
  try {
    const response = await fetch(path);
    const message = await response.text();

    if (!response.ok) throw new Error(message);

    document.getElementById('message').innerText = message;
    updateStatus();
  } catch(error) {
    document.getElementById('message').innerText =
      'Command failed: ' + error.message;
  }
}

function moveMotor() {
  const angle = document.getElementById('angle').value;
  const speed = document.getElementById('speed').value;

  if (angle < 1 || angle > 360) {
    document.getElementById('message').innerText =
      'Enter an angle between 1 and 360 degrees';
    return;
  }

  sendCommand('/move?angle=' + angle +
              '&dir=' + direction +
              '&speed=' + speed);
}

async function updateStatus() {
  try {
    const response = await fetch('/status');
    const data = await response.json();

    document.getElementById('position').innerText =
      data.angle.toFixed(1) + '°';

    document.getElementById('motorStatus').innerText =
      data.moving ? 'Motor moving' : 'Motor stopped';
  } catch(error) {}
}

setInterval(updateStatus, 500);
updateStatus();
</script>

</body>
</html>
)rawliteral";

// ---------------- Dashboard Handler ----------------
void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

// ---------------- Move Motor ----------------
void handleMove() {

  if (!server.hasArg("angle") ||
      !server.hasArg("dir") ||
      !server.hasArg("speed")) {

    server.send(400, "text/plain", "Missing movement parameters");
    return;
  }

  float angle = server.arg("angle").toFloat();
  float speed = server.arg("speed").toFloat();

  String direction = server.arg("dir");

  if (angle < 1 || angle > 360) {
    server.send(400, "text/plain", "Angle must be 1 to 360 degrees");
    return;
  }

  if (speed < MIN_ALLOWED_SPEED ||
      speed > MAX_ALLOWED_SPEED) {

    server.send(400, "text/plain", "Speed must be 50 to 600 steps/sec");
    return;
  }

  if (direction != "cw" && direction != "ccw") {
    server.send(400, "text/plain", "Invalid direction");
    return;
  }

  requestedSpeed = speed;

  stepper.setMaxSpeed(requestedSpeed);
  stepper.setAcceleration(ACCELERATION);

  long movementSteps =
    lround((angle / 360.0) * STEPS_PER_REVOLUTION);

  if (direction == "ccw") {
    movementSteps = -movementSteps;
  }

  long newTarget =
    stepper.currentPosition() + movementSteps;

  stepper.moveTo(newTarget);

  server.send(200, "text/plain", "Movement command accepted");
}

// ---------------- Stop Motor ----------------
void handleStop() {

  stepper.stop();

  server.send(200, "text/plain", "Motor stopping");
}

// ---------------- Return to Software Zero ----------------
void handleZero() {

  stepper.setMaxSpeed(requestedSpeed);
  stepper.setAcceleration(ACCELERATION);
  stepper.moveTo(0);

  server.send(200, "text/plain", "Returning to software zero");
}

// ---------------- Status ----------------
void handleStatus() {

  float currentAngle =
    stepper.currentPosition() * 360.0 /
    STEPS_PER_REVOLUTION;

  bool moving =
    stepper.distanceToGo() != 0;

  String json = "{";

  json += "\"angle\":";
  json += String(currentAngle, 2);

  json += ",\"moving\":";
  json += moving ? "true" : "false";

  json += "}";

  server.send(200, "application/json", json);
}

// ---------------- Setup ----------------
void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("ESP32 Wi-Fi Stepper Motor Control");

  stepper.setMaxSpeed(requestedSpeed);
  stepper.setAcceleration(ACCELERATION);
  stepper.setCurrentPosition(0);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println("Wi-Fi Access Point Started");
  Serial.print("SSID: ");
  Serial.println(ssid);

  Serial.print("Dashboard: http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/move", handleMove);
  server.on("/stop", handleStop);
  server.on("/zero", handleZero);
  server.on("/status", handleStatus);

  server.begin();

  Serial.println("Web server started");
}

// ---------------- Main Loop ----------------
void loop() {

  server.handleClient();

  // Non-blocking motor movement
  stepper.run();
}
