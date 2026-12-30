#include <AiConnectHTTP.h>
#include <WiFi.h>

const char* wifiName = "YOUR_WIFI_NAME";
const char* wifiPassword = "";
const char* deviceToken = ""; // Set a unique random token of at least 32 characters.

constexpr uint8_t adcPin = 34; // ADC1 pin on the original ESP32.

AiConnectMCP mcp;
AiConnectHTTP http(mcp);

String readAdc(JsonObjectConst) {
    return String(analogRead(adcPin));
}

void setup() {
    Serial.begin(115200);
    pinMode(adcPin, INPUT);
    analogReadResolution(12);

    mcp.addTool(
        "read_adc",
        "Read the analog sensor input. Returns a raw ADC value from 0 to 4095.",
        readAdc
    );

    WiFi.mode(WIFI_STA);
    WiFi.begin(wifiName, wifiPassword);
}

void loop() {
    static bool listening = false;
    static bool failed = false;
    if (!listening && !failed && WiFi.status() == WL_CONNECTED) {
        listening = http.start(deviceToken);
        failed = !listening;
        if (listening) {
            Serial.print("MCP endpoint: http://");
            Serial.print(WiFi.localIP());
            Serial.println("/mcp");
        } else {
            Serial.println("Set a device token of at least 32 characters.");
        }
    }

    http.loop();
    delay(2);
}
