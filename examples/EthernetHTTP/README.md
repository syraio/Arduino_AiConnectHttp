# Use AI tools over Ethernet

This example connects an ESP32 with a LAN8720 Ethernet interface to your local network. It provides a `hello` AI tool through AiConnectHTTP. Wi-Fi is not needed.

## What you need

- An ESP32 board with a LAN8720 Ethernet interface and an Ethernet cable.
- Arduino IDE with the ESP32 board package version 3.x, AiConnectMCP, AiConnectHTTP, and ArduinoJson 7 installed. See the [library README](../../README.md).
- A network with DHCP, and an AI app that supports Streamable HTTP and an authorization header.

## Set up

1. Connect the Ethernet interface to your network.
2. Open **File > Examples > AiConnectHTTP > EthernetHTTP** in Arduino IDE.
3. Check the PHY address, MDC and MDIO pins, power pin, and clock mode against your board's documentation. The values in this sketch are examples and do not fit every board.
4. Set `deviceToken` to a unique random value of at least 32 characters.
5. Select your ESP32 board and port, then upload the sketch.
6. Open **Serial Monitor** at 115200 baud. Once the board receives an IP address, it prints its MCP address.

## Connect an AI app

Add the printed address to a compatible MCP client and configure `Authorization: Bearer YOUR_DEVICE_TOKEN`, replacing the placeholder with your token. Ask it to use the `hello` tool; the response is `Hello from Ethernet!`.

This is unencrypted HTTP for a trusted local network. Keep the token private. If no address appears, check your Ethernet cable, DHCP, and the PHY and clock settings for your particular board.

The sketch compiles for a supported ESP32 configuration, but has not been tested on physical Ethernet hardware. Other Ethernet controllers supported by the ESP32 board package need their own initialization and pin settings. Ethernet support for non-ESP32 boards has not been added.
