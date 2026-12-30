# AiConnectHTTP

AiConnectHTTP makes your [AiConnectMCP](https://github.com/syraio/Arduino_AiConnectMCP) tools available to an AI app on your local network through a supported MCP connection. It runs on an ESP32 and serves requests over Wi-Fi.

Use it when your ESP32 and the AI app can reach each other on a trusted local network. You do not need a Syra account for this connection. For an internet-based AI service, such as ChatGPT or Claude, remote access may be needed.

Find the [source code on GitHub](https://github.com/syraio/Arduino_AiConnectHttp) and learn more on [syraio.com](https://syraio.com/).

## What you need

- An ESP32 and a Wi-Fi network.
- Arduino IDE with **esp32 by Espressif Systems** installed in Boards Manager.
- ArduinoJson 7, AiConnectMCP and AiConnectHTTP.
- An AI app that supports MCP over Streamable HTTP and an `Authorization` header.

## Install

1. In Arduino IDE, open **Sketch > Include Library > Manage Libraries** and install **ArduinoJson 7**.
2. Download the AiConnectMCP and AiConnectHTTP ZIPs from their GitHub repositories. Use a release ZIP when available, or **Code > Download ZIP**.
3. Select **Sketch > Include Library > Add .ZIP Library** and add each ZIP.

## Example: make a hello tool

Enter your Wi-Fi details and set `deviceToken` to a unique random string of at least 32 characters. Then upload this sketch:

```cpp
#include <WiFi.h>
#include <AiConnectHTTP.h>

const char* wifiName = "YOUR_WIFI_NAME";
const char* wifiPassword = "YOUR_WIFI_PASSWORD";
const char* deviceToken = ""; // Set a unique random token of at least 32 characters.

AiConnectMCP mcp;
AiConnectHTTP http(mcp);

String sayHello(JsonObjectConst) {
    return "Hello from ESP32!";
}

void setup() {
    Serial.begin(115200);
    WiFi.begin(wifiName, wifiPassword);
    while (WiFi.status() != WL_CONNECTED) delay(500);

    mcp.addTool("hello", "Say hello", sayHello);

    if (http.start(deviceToken)) {
        Serial.print("MCP address: http://");
        Serial.print(WiFi.localIP());
        Serial.println("/mcp");
    } else {
        Serial.println("Check the device token.");
    }
}

void loop() {
    http.loop();
    delay(1);
}
```

## Connect an AI assistant

1. Open **Serial Monitor** at **115200 baud** and copy the printed MCP address.
2. Add it to your AI app as a **Streamable HTTP** MCP server.
3. Set the request header `Authorization` to `Bearer YOUR_DEVICE_TOKEN`, replacing the placeholder with your token.
4. Discover the tools and call `hello`. It returns `Hello from ESP32!`.

The local endpoint uses unencrypted HTTP. Keep it on a trusted private network and keep the token secret. The token is separate from a Remote Access device key.

## More examples

Open **File > Examples > AiConnectHTTP > BasicHTTP** to read an analog input. Check the ADC pin and voltage range for your board.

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
