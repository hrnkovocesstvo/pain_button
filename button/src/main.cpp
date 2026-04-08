#include <WiFi.h>
#include <HTTPClient.h>

const char* SSID     = "TP-Link_D7D1";
const char* PASSWORD = "clovicek128Ba";
const char* SERVER   = "http://192.168.1.100:5000/button"; // your PC's IP

const int BUTTON_PIN = GPIO_NUM_23;  // GPIO0 = BOOT button, or change to your pin
const int TOUCH_PIN = T0;  // GPIO4, or try T1(2) T2(15) T3(13) T4(12) T5(14)
const int THRESHOLD = 30;  // lower = more sensitive, adjust to your setup
bool lastState = false;


void sendEvent(const char* event) {
    if (WiFi.status() != WL_CONNECTED) return;
    HTTPClient http;
    http.begin(SERVER);
    http.addHeader("Content-Type", "application/json");
    String body = String("{\"event\":\"") + event + "\"}";
    int code = http.POST(body);
    Serial.printf("POST /button event=%s → %d\n", event, code);
    http.end();
}

void setup() {
    Serial.begin(115200);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    WiFi.begin(SSID, PASSWORD);
    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500); Serial.print(".");
    }
    Serial.println("\nConnected! IP: " + WiFi.localIP().toString());
}

void loop() {
    bool touched = touchRead(TOUCH_PIN) < THRESHOLD;

    if (touched != lastState) {
        delay(20); // debounce
        touched = touchRead(TOUCH_PIN) < THRESHOLD;
        if (touched != lastState) {
            sendEvent(touched ? "pressed" : "released");
            Serial.printf("Touch %s\n", touched ? "pressed" : "released");
            lastState = touched;
        }
    }
}