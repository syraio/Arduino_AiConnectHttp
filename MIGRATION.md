# Migrating AiConnectHTTP to AiConnectMCP

This guide is for sketches using the earlier `AiConnectHTTP` API. Tool registration and MCP handling now live in the separate **AiConnectMCP** library; AiConnectHTTP handles the local HTTP connection.

## 1. Install the new core

Install ArduinoJson 7, AiConnectMCP and the updated AiConnectHTTP library. The HTTP library no longer needs AiConnectSerial. See [AiConnectMCP](https://github.com/syraio/Arduino_AiConnectMCP) and [AiConnectHTTP](https://github.com/syraio/Arduino_AiConnectHttp). These changes must be published or installed locally before a sketch can use them.

## 2. Change the MCP core type

Before:

```cpp
#include <AiConnectHTTP.h>

AiConnect tools;
AiConnectHTTP ai_http(tools);
```

After:

```cpp
#include <AiConnectHTTP.h>

AiConnectMCP mcp;
AiConnectHTTP ai_http(mcp);
```

The HTTP library includes `AiConnectMCP.h`. Keep both objects alive while the sketch runs.

## 3. Update tool registration

Change `tools.add(...)` to `mcp.addTool(...)`. Keep the existing tool name, description, callback and optional JSON schema:

```cpp
mcp.addTool("temperature", "Read the temperature", readTemperature);
```

## 4. Start HTTP

After connecting the ESP32 to Wi-Fi, change:

```cpp
ai_http.begin(deviceToken);
```

to:

```cpp
if (!ai_http.start(deviceToken)) {
    // Handle an invalid token or a server that is already started.
}
```

Continue calling `ai_http.loop()` from the sketch's `loop()`. The device token must be a unique random value of at least 32 characters. The local MCP endpoint remains `http://BOARD_IP/mcp`, with `Authorization: Bearer YOUR_DEVICE_TOKEN`. Use it only on a trusted private network.

Open **File > Examples > AiConnectHTTP > BasicHTTP** for a complete updated sketch. See the [AI Connect website](https://syraio.com/ai-connect/) for the project overview.
