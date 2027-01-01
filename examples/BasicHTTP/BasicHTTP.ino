#include <AiConnectHTTP.h>
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#else
#include <WiFi.h>
#endif

const char* wifiName = "YOUR_WIFI_NAME";
const char* wifiPassword = "";
const char* deviceToken = ""; // Set a unique random token of at least 32 characters.

#if defined(ESP8266)
constexpr uint8_t adcPin = A0;
#else
constexpr uint8_t adcPin = 34; // ADC1 pin on the original ESP32.
#endif

AiConnectMCP mcp;
AiConnectHTTP ai_http(mcp);

String readAdc(JsonObjectConst) {
    return String(analogRead(adcPin));
}

void setup() {
    Serial.begin(115200);
    pinMode(adcPin, INPUT);
#if defined(ESP32)
    analogReadResolution(12);
#endif

    mcp.addTool(
        "read_adc",
        "Read the raw analog sensor input.",
        readAdc
    );

    WiFi.mode(WIFI_STA);
    WiFi.begin(wifiName, wifiPassword);
}

void loop() {
    static bool listening = false;
    static bool failed = false;
    if (!listening && !failed && WiFi.status() == WL_CONNECTED) {
        listening = ai_http.start(deviceToken);
        failed = !listening;
        if (listening) {
            Serial.print("MCP endpoint: http://");
            Serial.print(WiFi.localIP());
            Serial.println("/mcp");
        } else {
            Serial.println("Set a device token of at least 32 characters.");
        }
    }

    ai_http.loop();
    delay(2);
}
