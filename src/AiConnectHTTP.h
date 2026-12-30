#pragma once
#include <AiConnectMCP.h>
#include <WebServer.h>

class AiConnectHTTP {
public:
    explicit AiConnectHTTP(AiConnectMCP& mcp, uint16_t port = 80);
    bool start(const char* token);
    void loop();
private:
    AiConnectMCP& mcp_;
    WebServer server_;
    String token_;
    bool started_ = false;
    void handleRequest();
    bool authorized();
};
