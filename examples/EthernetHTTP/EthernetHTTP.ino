#include <ETH.h>
#include <AiConnectHTTP.h>

// These are example pins for an ESP32 with a LAN8720 PHY. Check your board.
constexpr int phyAddress = 0;
constexpr int mdcPin = 23;
constexpr int mdioPin = 18;
constexpr int powerPin = -1;
const char* deviceToken = ""; // Set a unique random token of at least 32 characters.

AiConnectMCP mcp;
AiConnectHTTP ai_http(mcp);

String sayHello(JsonObjectConst) {
    return "Hello from Ethernet!";
}

void setup() {
    Serial.begin(115200);
    mcp.addTool("hello", "Say hello over Ethernet", sayHello);

    if (!ETH.begin(ETH_PHY_LAN8720, phyAddress, mdcPin, mdioPin,
                   powerPin, ETH_CLOCK_GPIO0_IN)) {
        Serial.println("Could not start Ethernet. Check the PHY settings.");
    }
}

void loop() {
    static bool started = false;
    static bool failed = false;

    if (!started && !failed && ETH.localIP() != IPAddress(0, 0, 0, 0)) {
        started = ai_http.start(deviceToken);
        failed = !started;
        if (started) {
            Serial.print("MCP address: http://");
            Serial.print(ETH.localIP());
            Serial.println("/mcp");
        } else {
            Serial.println("Set a device token of at least 32 characters.");
        }
    }

    ai_http.loop();
    delay(2);
}
