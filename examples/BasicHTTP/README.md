# Read an analog input over Wi-Fi

This example creates an AI tool named `read_adc` on an ESP32 or ESP8266. When your AI app calls it, the board reads an analog input and returns its raw value over your local Wi-Fi network.

## What you need

- An ESP32 or ESP8266 and Arduino IDE with its board package installed.
- **AiConnectMCP**, **AiConnectHTTP**, and **ArduinoJson 7**. Follow the [library installation guide](../../README.md).
- Wi-Fi and an analog sensor with an output voltage supported by your board.

## Connect the sensor

Connect the sensor's analog output to **GPIO 34** on an original ESP32, or **A0** on an ESP8266 board, and its ground to **GND**. Power the sensor as described in its instructions and check that its output voltage is safe for the board. Boards may need a different ADC pin or have different input voltage limits; change `adcPin` in the sketch to match.

## Set up and upload

1. Open **File > Examples > AiConnectHTTP > BasicHTTP** in Arduino IDE.
2. Set `wifiName` and `wifiPassword` to your Wi-Fi details.
3. Set `deviceToken` to a unique random value of at least 32 characters. Keep it private.
4. Select your board and port, then upload the sketch.
5. Open **Tools > Serial Monitor** at **115200 baud**. After the board connects to Wi-Fi, it prints an address such as `http://192.168.1.50/mcp`.

## Connect your AI app

Use the address printed by your board as the MCP server address in a compatible Streamable HTTP client. Configure the client to send this header, replacing the example value with your token:

```text
Authorization: Bearer YOUR_DEVICE_TOKEN
```

Ask your assistant to use `read_adc`. The result is a raw reading; its range depends on your board; it is not automatically a temperature or voltage. How you convert it depends on your sensor.

The board and client need to reach each other on your local network. This example uses unencrypted HTTP, so use it only on a trusted private network. For access from the internet, see [AiConnectRemote](https://github.com/syraio/Arduino_AiConnectRemote).

## If it does not connect

Check the Wi-Fi name and password, token, printed address, and that your client supports the authorization header. The address may change when the board reconnects. If no address appears, check that the board connected to Wi-Fi and that the token has at least 32 characters.
