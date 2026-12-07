#pragma once

#include <AiConnect.h>
#include <WebServer.h>

class AiConnectHTTP {
public:
    explicit AiConnectHTTP(AiConnect& tools, uint16_t port = 80);

    // Start after the ESP32 has joined the network. Use a unique token of at least 32 characters.
    bool begin(const char* token);
    void loop();

private:
    AiConnect& _tools;
    WebServer _server;
    String _token;
    bool _started = false;

    void handleRequest();
    bool authorized();
};
