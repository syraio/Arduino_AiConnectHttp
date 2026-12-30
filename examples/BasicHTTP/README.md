# Read an analog sensor over HTTP

Follow the library README to install dependencies. Enter Wi-Fi details and a unique random token of at least 32 characters. Connect a sensor to a suitable ADC pin, choose the pin and input range for your board, and upload the sketch. On the original ESP32 the example uses GPIO 34.

Open Serial Monitor at 115200 baud for the local MCP address. In a Streamable HTTP MCP client, connect to that address with `Authorization: Bearer YOUR_DEVICE_TOKEN`, then call `read_adc`. Keep the endpoint on a trusted private network.
