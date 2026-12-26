/*
  Computer Networks Assignment 2
  ESP32 Wi-Fi Access Point + 6G Web Page

  Wi-Fi name (SSID): 250201036
  Wi-Fi password:    12345678
  Web page address:  http://192.168.4.1
*/

#include <WiFi.h>
#include <WebServer.h>

const char* AP_SSID = "250201036";
const char* AP_PASSWORD = "12345678";

WebServer server(80);

const int LED_PIN = 2;

bool ledBlink = false;
bool ledState = false;
unsigned long lastBlink = 0;

void setLed(bool on) {
  digitalWrite(LED_PIN, on ? HIGH : LOW);
}

const char PAGE_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>6G - The Future of Wireless Communication</title>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body {
    font-family: Arial, Helvetica, sans-serif;
    background: #07111f;
    color: #eaf2ff;
    line-height: 1.6;
  }
  .hero {
    text-align: center;
    padding: 64px 20px 52px;
    background: linear-gradient(135deg, #0b2a5b 0%, #075e75 48%, #0a7c66 100%);
  }
  .badge {
    display: inline-block;
    padding: 6px 14px;
    border: 1px solid rgba(255,255,255,.55);
    border-radius: 999px;
    font-size: 13px;
    letter-spacing: 2px;
    text-transform: uppercase;
    margin-bottom: 18px;
    background: rgba(255,255,255,.10);
  }
  h1 {
    font-size: 64px;
    line-height: 1;
    letter-spacing: 2px;
    margin-bottom: 12px;
  }
  .hero h2 {
    font-size: 26px;
    font-weight: normal;
    margin-bottom: 16px;
  }
  .hero p {
    max-width: 760px;
    margin: 0 auto;
    color: #d8ecff;
    font-size: 17px;
  }
  .wrap {
    max-width: 1080px;
    margin: 0 auto;
    padding: 34px 18px 10px;
  }
  .cards {
    display: grid;
    grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
    gap: 16px;
    margin-bottom: 34px;
  }
  .card {
    background: #0e1d33;
    border: 1px solid #1d3a5f;
    border-top: 4px solid #19c2a6;
    border-radius: 14px;
    padding: 20px;
  }
  .card .num {
    font-size: 30px;
    font-weight: bold;
    color: #35e0c2;
    margin-bottom: 6px;
  }
  .card h3 { font-size: 18px; margin-bottom: 8px; }
  .card p { color: #b9cbe2; font-size: 15px; }
  section { margin-bottom: 34px; }
  section > h2 {
    font-size: 28px;
    margin-bottom: 14px;
    color: #ffffff;
  }
  section > p {
    color: #c6d6ea;
    margin-bottom: 14px;
    font-size: 16px;
  }
  .grid {
    display: grid;
    grid-template-columns: repeat(auto-fit, minmax(240px, 1fr));
    gap: 16px;
  }
  .feature {
    background: #0b1930;
    border: 1px solid #1a3357;
    border-radius: 14px;
    padding: 20px;
  }
  .feature h3 {
    color: #35e0c2;
    font-size: 19px;
    margin-bottom: 8px;
  }
  .feature p { color: #b9cbe2; font-size: 15px; }
  table {
    width: 100%;
    border-collapse: collapse;
    overflow: hidden;
    border-radius: 12px;
    background: #0b1930;
  }
  th, td {
    padding: 14px;
    text-align: left;
    border-bottom: 1px solid #1a3357;
    font-size: 15px;
  }
  th {
    background: #0b2a5b;
    color: #ffffff;
  }
  td { color: #c6d6ea; }
  td:first-child { color: #ffffff; font-weight: bold; }
  .timeline {
    display: grid;
    grid-template-columns: repeat(auto-fit, minmax(150px, 1fr));
    gap: 12px;
    text-align: center;
  }
  .step {
    background: #0e1d33;
    border: 1px solid #1d3a5f;
    border-radius: 14px;
    padding: 18px 12px;
  }
  .step strong {
    display: block;
    font-size: 24px;
    color: #35e0c2;
    margin-bottom: 6px;
  }
  .step span { color: #b9cbe2; font-size: 14px; }
  .note {
    background: #0a2e2a;
    border-left: 5px solid #19c2a6;
    border-radius: 10px;
    padding: 18px 20px;
    color: #d7fff6;
  }
  footer {
    text-align: center;
    padding: 28px 18px 38px;
    color: #8fa8c4;
    font-size: 14px;
  }
  @media (max-width: 600px) {
    h1 { font-size: 48px; }
    .hero h2 { font-size: 21px; }
    th, td { padding: 10px; font-size: 14px; }
  }
</style>
</head>
<body>

<header class="hero">
  <div class="badge">Computer Networks Assignment 2</div>
  <h1>6G</h1>
  <h2>The Future of Wireless Communication</h2>
  <p>
    6G is the next generation of mobile networks after 5G. Researchers are
    designing it to be much faster, smarter, and more reliable, so future
    devices can communicate almost instantly anywhere.
  </p>
</header>

<main class="wrap">

  <div class="cards">
    <div class="card">
      <div class="num">2030</div>
      <h3>Expected Arrival</h3>
      <p>6G is still in research. Early commercial networks are expected around the year 2030.</p>
    </div>
    <div class="card">
      <div class="num">THz</div>
      <h3>New Spectrum</h3>
      <p>6G may use very high-frequency terahertz bands to carry huge amounts of data.</p>
    </div>
    <div class="card">
      <div class="num">AI</div>
      <h3>AI-Native Network</h3>
      <p>Artificial intelligence may manage traffic, predict problems, and improve signal quality automatically.</p>
    </div>
    <div class="card">
      <div class="num">Low Delay</div>
      <h3>Almost Real-Time</h3>
      <p>Very low latency can support remote surgery, smart vehicles, and instant virtual worlds.</p>
    </div>
  </div>

  <section>
    <h2>What Is 6G?</h2>
    <p>
      Every mobile generation improved wireless communication. 2G gave us
      mobile calls and SMS, 3G brought mobile internet, 4G made video and apps
      fast, and 5G connected machines and smart devices. 6G aims to go further:
      it will connect people, machines, vehicles, satellites, and intelligent
      systems in one fast and reliable network.
    </p>
    <p>
      The goal is not only higher speed. 6G research also focuses on energy
      efficiency, security, precise location sensing, and coverage in remote
      areas where normal mobile towers are difficult to install.
    </p>
  </section>

  <section>
    <h2>Key Features of 6G</h2>
    <div class="grid">
      <div class="feature">
        <h3>Extremely Fast Data</h3>
        <p>Wider radio channels and new spectrum can allow much higher data rates than 5G, making large downloads and ultra-high-quality streaming easier.</p>
      </div>
      <div class="feature">
        <h3>Ultra-Low Latency</h3>
        <p>Latency means delay. Lower delay helps applications that need instant response, such as self-driving vehicles, robotics, and remote control systems.</p>
      </div>
      <div class="feature">
        <h3>Massive Connectivity</h3>
        <p>6G is expected to connect a very large number of sensors and Internet of Things devices in smart cities, farms, factories, and homes.</p>
      </div>
      <div class="feature">
        <h3>Integrated Sensing</h3>
        <p>Future networks may sense the position and movement of objects, helping traffic safety, indoor navigation, and environment monitoring.</p>
      </div>
      <div class="feature">
        <h3>Satellite Coverage</h3>
        <p>Satellites and high-altitude platforms may extend coverage to mountains, deserts, oceans, and rural areas.</p>
      </div>
      <div class="feature">
        <h3>Energy Efficiency</h3>
        <p>Smarter radios and AI-based control can reduce wasted energy, which is important because future networks will serve billions of devices.</p>
      </div>
    </div>
  </section>

  <section>
    <h2>5G vs 6G</h2>
    <table>
      <tr>
        <th>Feature</th>
        <th>5G</th>
        <th>6G Vision</th>
      </tr>
      <tr>
        <td>Main Goal</td>
        <td>Fast mobile broadband and IoT</td>
        <td>Intelligent, sensing, everywhere connectivity</td>
      </tr>
      <tr>
        <td>Spectrum</td>
        <td>Sub-6 GHz and millimeter wave</td>
        <td>Includes research into terahertz bands</td>
      </tr>
      <tr>
        <td>Intelligence</td>
        <td>AI used in parts of the network</td>
        <td>AI designed into the network from the start</td>
      </tr>
      <tr>
        <td>Coverage</td>
        <td>Mainly terrestrial towers</td>
        <td>Towers, satellites, drones, and space networks</td>
      </tr>
      <tr>
        <td>Status</td>
        <td>Commercially deployed</td>
        <td>Research stage, expected around 2030</td>
      </tr>
    </table>
  </section>

  <section>
    <h2>Future Applications</h2>
    <div class="grid">
      <div class="feature">
        <h3>Smart Healthcare</h3>
        <p>Remote patient monitoring, connected ambulances, and specialist support for hospitals in distant areas.</p>
      </div>
      <div class="feature">
        <h3>Autonomous Vehicles</h3>
        <p>Cars can exchange road, traffic, and hazard information quickly to improve safety.</p>
      </div>
      <div class="feature">
        <h3>Immersive Worlds</h3>
        <p>Augmented and virtual reality can become smoother for education, training, gaming, and virtual meetings.</p>
      </div>
      <div class="feature">
        <h3>Smart Cities</h3>
        <p>Traffic lights, cameras, utilities, and public services can share data in real time.</p>
      </div>
      <div class="feature">
        <h3>Industry 5.0</h3>
        <p>Robots and machines in factories can coordinate precisely with human workers.</p>
      </div>
      <div class="feature">
        <h3>Digital Twins</h3>
        <p>Real objects, buildings, or cities can have live digital copies for testing and planning.</p>
      </div>
    </div>
  </section>

  <section>
    <h2>Challenges</h2>
    <p>
      6G also has difficult challenges. Terahertz signals travel short
      distances and can be blocked easily, so many small base stations may be
      needed. New hardware, strong security, privacy protection, low cost, and
      international standards are also necessary before 6G can become common.
    </p>
    <div class="note">
      In short, 6G is not only about faster internet. It is about an intelligent
      network that can communicate, sense, compute, and connect almost everything.
    </div>
  </section>

  <section>
    <h2>Mobile Generations</h2>
    <div class="timeline">
      <div class="step"><strong>1G</strong><span>Analog voice calls</span></div>
      <div class="step"><strong>2G</strong><span>Digital calls and SMS</span></div>
      <div class="step"><strong>3G</strong><span>Mobile internet</span></div>
      <div class="step"><strong>4G</strong><span>Fast apps and video</span></div>
      <div class="step"><strong>5G</strong><span>IoT and low latency</span></div>
      <div class="step"><strong>6G</strong><span>AI, sensing, everywhere</span></div>
    </div>
  </section>

  <section>
    <h2>ESP32 LED Control</h2>
    <p>Control the LED light on the ESP32 board from this webpage.</p>
    <div class="grid">
      <div class="feature"><h3>Light ON</h3><p>Turn the LED on.</p><br><button onclick="led('on')" style="padding:12px 22px;border:0;border-radius:10px;background:#19c2a6;color:#04121f;font-weight:bold;font-size:16px">ON</button></div>
      <div class="feature"><h3>Light OFF</h3><p>Turn the LED off.</p><br><button onclick="led('off')" style="padding:12px 22px;border:0;border-radius:10px;background:#eaf2ff;color:#04121f;font-weight:bold;font-size:16px">OFF</button></div>
      <div class="feature"><h3>Blink Light</h3><p>Make the LED blink again and again.</p><br><button onclick="led('blink')" style="padding:12px 22px;border:0;border-radius:10px;background:#ffb020;color:#04121f;font-weight:bold;font-size:16px">BLINK</button></div>
    </div>
    <p id="ledStatus" style="margin-top:14px;color:#35e0c2;font-weight:bold"></p>
  </section>

</main>

<footer>
  Hosted on an ESP32 Access Point<br>
  Abdul Hannan | Roll No: 250201036 | Computer Networks Assignment 2
</footer>

<script>
function led(mode) {
  fetch('/led/' + mode, { cache: 'no-store' })
    .then(function(r) { return r.text(); })
    .then(function(t) {
      document.getElementById('ledStatus').textContent = t;
    })
    .catch(function(e) {
      document.getElementById('ledStatus').textContent = 'LED command failed. Check Wi-Fi connection.';
    });
}
</script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.send_P(200, "text/html", PAGE_HTML);
}

void sendLedMessage(const char* message) {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.send(200, "text/plain", message);
}

void handleLedOn() {
  ledBlink = false;
  ledState = true;
  setLed(true);
  Serial.println("LED ON command");
  sendLedMessage("LED is ON");
}

void handleLedOff() {
  ledBlink = false;
  ledState = false;
  setLed(false);
  Serial.println("LED OFF command");
  sendLedMessage("LED is OFF");
}

void handleLedBlink() {
  ledBlink = true;
  ledState = true;
  lastBlink = millis();
  setLed(true);
  Serial.println("LED BLINK command");
  sendLedMessage("LED is BLINKING");
}

void handleNotFound() {
  // Send unknown addresses back to the main page.
  // This also helps phones that try captive-portal check URLs.
  server.sendHeader("Location", "http://192.168.4.1/", true);
  server.send(302, "text/plain", "");
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  delay(500);

  WiFi.mode(WIFI_AP);

  // Channel 6, visible SSID, maximum 8 connected users.
  bool started = WiFi.softAP(AP_SSID, AP_PASSWORD, 6, 0, 8);

  Serial.println();
  if (started) {
    Serial.println("ESP32 Access Point started successfully.");
  } else {
    Serial.println("ESP32 Access Point failed to start.");
  }

  Serial.print("Wi-Fi name: ");
  Serial.println(AP_SSID);
  Serial.print("Password: ");
  Serial.println(AP_PASSWORD);
  Serial.print("Open this address: http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, handleRoot);
  server.on("/led/on", HTTP_GET, handleLedOn);
  server.on("/led/off", HTTP_GET, handleLedOff);
  server.on("/led/blink", HTTP_GET, handleLedBlink);
  server.onNotFound(handleNotFound);
  server.begin();

  Serial.println("Web server started on port 80.");
}

void loop() {
  server.handleClient();

  if (ledBlink && millis() - lastBlink >= 500) {
    lastBlink = millis();
    ledState = !ledState;
    setLed(ledState);
  }

  delay(2);
}
