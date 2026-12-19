
#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- الإعدادات ----------
#define DHTPIN   4
#define DHTTYPE  DHT22          // DHT11 على الهاردوير الحقيقي
const char* WIFI_SSID = "Wokwi-GUEST";   
const char* WIFI_PASS = "";

// ThingSpeak 
const String TS_API_KEY = "";   // Write API Key من thingspeak.com

// ---------- الكائنات ----------
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);
WebServer server(80);

float temperature = NAN, humidity = NAN;
unsigned long lastRead = 0, lastUpload = 0;

// ---------- صفحة الـ Dashboard ----------
const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="ar" dir="rtl"><head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>محطة الطقس الذكية</title>
<style>
body{font-family:sans-serif;background:#0f172a;color:#fff;text-align:center;margin:0;padding:20px}
.card{background:#1e293b;border-radius:16px;padding:24px;margin:16px auto;max-width:340px}
.v{font-size:3rem;font-weight:bold}.t{color:#f97316}.h{color:#38bdf8}
small{color:#94a3b8}
</style></head><body>
<h2>🌦️ محطة الطقس الذكية</h2>
<div class="card"><div>🌡️ درجة الحرارة</div><div class="v t"><span id="t">--</span>°C</div></div>
<div class="card"><div>💧 الرطوبة</div><div class="v h"><span id="h">--</span>%</div></div>
<small>تحديث تلقائي كل 3 ثواني</small>
<script>
async function u(){try{const r=await fetch('/data');const d=await r.json();
document.getElementById('t').textContent=d.temperature.toFixed(1);
document.getElementById('h').textContent=d.humidity.toFixed(0);}catch(e){}}
u();setInterval(u,3000);
</script></body></html>
)rawliteral";

void handleRoot() { server.send_P(200, "text/html", PAGE); }

void handleData() {
  String json = "{\"temperature\":" + String(isnan(temperature) ? 0 : temperature, 1) +
                ",\"humidity\":" + String(isnan(humidity) ? 0 : humidity, 0) + "}";
  server.send(200, "application/json", json);
}

void connectWiFi() {
  lcd.clear(); lcd.print("Connecting WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries++ < 40) { delay(250); Serial.print("."); }
  lcd.clear();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi OK, IP: " + WiFi.localIP().toString());
    lcd.print("WiFi Connected");
    lcd.setCursor(0, 1); lcd.print(WiFi.localIP());
  } else {
    Serial.println("\nWiFi FAILED");
    lcd.print("WiFi Failed");
  }
  delay(1500);
}

void uploadThingSpeak() {
  if (TS_API_KEY.length() == 0 || WiFi.status() != WL_CONNECTED) return;
  HTTPClient http;
  String url = "http://api.thingspeak.com/update?api_key=" + TS_API_KEY +
               "&field1=" + String(temperature, 1) + "&field2=" + String(humidity, 0);
  http.begin(url);
  int code = http.GET();
  Serial.println("ThingSpeak: " + String(code));
  http.end();
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  lcd.init(); lcd.backlight();
  lcd.print("Weather Station");
  delay(1000);

  connectWiFi();
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();
  if (millis() - lastRead >= 2000) {
    lastRead = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (isnan(t) || isnan(h)) {
      Serial.println("DHT read error");
      lcd.clear(); lcd.print("Sensor Error!");
    } else {
      temperature = t; humidity = h;
      Serial.printf("Temp: %.1f C | Hum: %.0f %%\n", t, h);
      lcd.clear();
      lcd.setCursor(0, 0); lcd.print("Temp: "); lcd.print(t, 1); lcd.print((char)223); lcd.print("C");
      lcd.setCursor(0, 1); lcd.print("Hum : "); lcd.print(h, 0); lcd.print("%");
    }
  }

  if (millis() - lastUpload >= 20000) {
    lastUpload = millis();
    uploadThingSpeak();
  }
}
