#pragma once
#include <AiConnectMCP.h>
#if defined(ESP8266)
#include <ESP8266WebServer.h>
using AiConnectWebServer = ESP8266WebServer;
#elif defined(ESP32)
#include <WebServer.h>
using AiConnectWebServer = WebServer;
#else
#error "AiConnectHTTP currently supports ESP32 and ESP8266 boards."
#endif

class AiConnectHTTP {
public:
    explicit AiConnectHTTP(AiConnectMCP& mcp, uint16_t port = 80);
    bool start(const char* token);
    void loop();
private:
    AiConnectMCP& mcp_;
    AiConnectWebServer server_;
    String token_;
    bool started_ = false;
    void handleRequest();
    bool authorized();
};
