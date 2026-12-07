# AiConnectHTTP

Turn functions in an ESP32 sketch into tools that an MCP client can discover and call over Wi-Fi. For example, an AI assistant can ask the ESP32 to read an analog sensor. Connect your client directly to the board at `http://BOARD_IP/mcp`.

## Install

1. In Arduino IDE, install **esp32 by Espressif Systems** from Boards Manager and **ArduinoJson 7** from Library Manager. The examples were compiled with Arduino-ESP32 3.3.7.
2. Choose **Sketch → Include Library → Add .ZIP Library**. Add the **AiConnectSerial** ZIP first, then the **AiConnectHTTP** ZIP. AiConnectSerial provides the shared tool registry.
3. Select your ESP32 board and its upload port.

## Example 1 · Read an analog sensor

Open **File → Examples → AiConnectHTTP → BasicHTTP** or copy the sketch below into a new sketch. On an original ESP32, connect the sensor's analog output to GPIO 34 and its ground to ESP32 GND. For a different ESP32 board, set `adcPin` to a supported ADC1 pin. Check your board's ADC input range before connecting the sensor. [Espressif ADC guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html)

Set your Wi-Fi credentials and a unique random `deviceToken` of at least 32 characters. Upload the sketch and open the Serial Monitor at **115200 baud** to find the MCP URL.

```cpp
#include <AiConnectHTTP.h>
#include <WiFi.h>

const char* wifiName = "YOUR_WIFI_NAME";
const char* wifiPassword = "";
const char* deviceToken = ""; // Set a unique random token of at least 32 characters.

constexpr uint8_t adcPin = 34; // ADC1 pin on the original ESP32.

AiConnect tools;
AiConnectHTTP http(tools);

String readAdc(JsonObjectConst) {
    return String(analogRead(adcPin));
}

void setup() {
    Serial.begin(115200);
    pinMode(adcPin, INPUT);
    analogReadResolution(12);

    tools.add(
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
        listening = http.begin(deviceToken);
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
```

`read_adc` takes no arguments and returns a fresh raw reading from 0 to 4095. To report temperature in degrees from an analog temperature sensor, apply the calibration for that sensor.

## Connect an MCP client

Add a server using **Streamable HTTP**. Use the URL printed by the ESP32 and set the request header `Authorization` to `Bearer YOUR_DEVICE_TOKEN`. Then ask your assistant “Read the analog sensor value.”

## Example 2 · Add a tool with an argument

To let the client check whether a reading has reached a threshold, add this callback above `setup()` in the ADC sketch.

```cpp
String checkAdcThreshold(JsonObjectConst arguments) {
    JsonVariantConst input = arguments["threshold"];
    if (!input.is<int>()) {
        return "Provide an integer threshold from 0 to 4095.";
    }

    const int threshold = input.as<int>();
    if (threshold < 0 || threshold > 4095) {
        return "Provide an integer threshold from 0 to 4095.";
    }

    const int reading = analogRead(adcPin);
    return String(reading) + (reading >= threshold
        ? " (at or above threshold)"
        : " (below threshold)");
}
```

Register it in `setup()`, alongside `read_adc`. The schema tells the client which arguments to send. The callback validates the supplied value.

```cpp
tools.add(
    "check_adc_threshold",
    "Read the sensor and compare it with a raw ADC threshold.",
    checkAdcThreshold,
    R"({"type":"object","properties":{"threshold":{"type":"integer","minimum":0,"maximum":4095}},"required":["threshold"]})"
);
```

After uploading, call the new tool with `{"threshold": 2000}` or ask your AI client “Is the sensor reading at least 2000?”

## Configuration and troubleshooting

- **Port** defaults to 80. Use `AiConnectHTTP http(tools, 8080);` for a custom port and connect to `http://BOARD_IP:8080/mcp`.
- **Wi-Fi and HTTP** use plain HTTP on a trusted private network. Clients need to reach the board over the network. Browser requests with an `Origin` header are rejected. The board returns JSON and uses stateless Streamable HTTP, with no SSE stream.
- **Serial alongside HTTP** can use the same registry. Call `tools.begin(Serial)` after opening the stream, and call both `tools.loop()` and `http.loop()` in the Arduino loop. Send debug output to a different channel so the MCP serial stream carries only JSON-RPC.
- **No URL in Serial Monitor** usually means the ESP32 has yet to join Wi-Fi or the token is shorter than 32 characters. Check the sketch settings and the monitor baud rate.
- **HTTP 401** means the request needs the exact bearer token from the sketch. **HTTP 405** with valid credentials means the endpoint expects a POST with a JSON-RPC message.

## Supported boards

Use **esp32 by Espressif Systems**, version **3.3.7**, in Arduino IDE. For the ADC example, set `adcPin` to the value in the last column.

| Board | Arduino IDE board selection | `adcPin` |
| --- | --- | --- |
| [ESP32-DevKitC V4](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/user_guide.html) and common ESP32-WROOM-32 dev boards | ESP32 Dev Module | `34` (GPIO 34) |
| [Arduino Nano ESP32](https://docs.arduino.cc/hardware/nano-esp32/) | Arduino Nano ESP32, under the Espressif board package | `A0` |
| [ESP32-S3-DevKitC-1](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/index.html) | ESP32S3 Dev Module | `4` (GPIO 4) |
| [ESP32-C3-DevKitM-1](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32c3/esp32-c3-devkitm-1/user_guide.html) | ESP32C3 Dev Module | `4` (GPIO 4) |
