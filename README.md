# AiConnectHTTP

AiConnectHTTP makes your [AiConnectMCP](https://github.com/syraio/Arduino_AiConnectMCP) tools available to an AI app on your local network through a supported MCP connection. It runs on ESP32 and ESP8266 boards. It can use Wi-Fi or a supported ESP32 Ethernet connection.

Use it when your board and the AI app can reach each other on a trusted local network. You do not need a Syra account for this connection. For an internet-based AI service, such as ChatGPT or Claude, remote access may be needed.

Find the [source code on GitHub](https://github.com/syraio/Arduino_AiConnectHttp) and learn more on [syraio.com](https://syraio.com/).

## What you need

- An ESP32 or ESP8266 and a local network connection. Use Wi-Fi, or Ethernet with a compatible ESP32 board.
- Arduino IDE with the board package for your ESP32 or ESP8266 installed in Boards Manager.
- ArduinoJson 7, AiConnectMCP and AiConnectHTTP.
- An AI app that supports MCP over Streamable HTTP and an `Authorization` header.

## Install

1. In Arduino IDE, open **Sketch > Include Library > Manage Libraries** and install **ArduinoJson 7**.
2. Download the AiConnectMCP and AiConnectHTTP ZIPs from their GitHub repositories. Use a release ZIP when available, or **Code > Download ZIP**.
3. Select **Sketch > Include Library > Add .ZIP Library** and add each ZIP.

## Example: make a hello tool

Enter your Wi-Fi details and set `deviceToken` to a unique random string of at least 32 characters. Then upload this sketch:

```cpp
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#else
#include <WiFi.h>
#endif
#include <AiConnectHTTP.h>

const char* wifiName = "YOUR_WIFI_NAME";
const char* wifiPassword = "YOUR_WIFI_PASSWORD";
const char* deviceToken = ""; // Set a unique random token of at least 32 characters.

AiConnectMCP mcp;
AiConnectHTTP ai_http(mcp);

String sayHello(JsonObjectConst) {
    return "Hello from my board!";
}

void setup() {
    Serial.begin(115200);
    WiFi.begin(wifiName, wifiPassword);
    while (WiFi.status() != WL_CONNECTED) delay(500);

    mcp.addTool("hello", "Say hello", sayHello);

    if (ai_http.start(deviceToken)) {
        Serial.print("MCP address: http://");
        Serial.print(WiFi.localIP());
        Serial.println("/mcp");
    } else {
        Serial.println("Check the device token.");
    }
}

void loop() {
    ai_http.loop();
    delay(1);
}
```

`mcp` stores the tools. `ai_http` makes those tools available on your local network. Call `ai_http.loop()` regularly to handle requests.

## Connect an AI assistant

1. Open **Serial Monitor** at **115200 baud** and copy the printed MCP address.
2. Add it to your AI app as a **Streamable HTTP** MCP server.
3. Set the request header `Authorization` to `Bearer YOUR_DEVICE_TOKEN`, replacing the placeholder with your token.
4. Discover the tools and call `hello`. It returns `Hello from my board!`.

The local endpoint uses unencrypted HTTP. Keep it on a trusted private network and keep the token secret. The token is separate from a Remote Access device key.

## Change the HTTP port

AiConnectHTTP uses port **80** by default. To use another port, pass it when you create the object:

```cpp
AiConnectMCP mcp;
AiConnectHTTP ai_http(mcp, 8080);
```

For port 8080, connect your AI app to `http://BOARD_IP:8080/mcp`, replacing `BOARD_IP` with the board's IP address. If you use the example above, update the address printed by `Serial.println` to include `:8080` too.
## More examples

Open **File > Examples > AiConnectHTTP > BasicHTTP** to read an analog input over Wi-Fi, or **EthernetHTTP** for an ESP32 Ethernet example. Check the ADC pin and voltage range for your board.

Updating an older sketch? Follow the [migration guide](MIGRATION.md).

## Cloud AI apps

Claude's remote connectors and ChatGPT connect through the internet. A private local address such as `http://192.168.1.50/mcp` is not directly reachable from them. For internet access, see [AiConnectRemote](https://github.com/syraio/Arduino_AiConnectRemote). The local HTTP endpoint requires its own token and is intended for a trusted private network.

## AI app setup guides

- [Claude: custom remote connectors](https://support.claude.com/en/articles/11175166-get-started-with-custom-connectors-using-remote-mcp)
- [ChatGPT: connect custom MCP servers](https://help.openai.com/en/articles/12584461-connecting-custom-mcp-servers-in-chatgpt)
- [VS Code and GitHub Copilot: add MCP servers](https://code.visualstudio.com/docs/agent-customization/mcp-servers)
- [Gemini CLI: configure MCP servers](https://geminicli.com/docs/tools/mcp-server/)

## References

- [AiConnectHTTP source on GitHub](https://github.com/syraio/Arduino_AiConnectHttp)
- [AiConnectMCP core](https://github.com/syraio/Arduino_AiConnectMCP)
- [AI Connect website](https://syraio.com/ai-connect/) ? [Syra Technology](https://syraio.com/)
