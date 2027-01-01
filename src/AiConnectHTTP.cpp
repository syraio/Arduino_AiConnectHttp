#include "AiConnectHTTP.h"

AiConnectHTTP::AiConnectHTTP(AiConnectMCP& mcp, uint16_t port)
    : mcp_(mcp), server_(port) {}

bool AiConnectHTTP::start(const char* token) {
    if (started_ || !token || strlen(token) < 32) return false;
    token_ = token;
    if (token_ != token) return false;

    const char* headers[] = {"Authorization", "Origin", "MCP-Protocol-Version", "Content-Type", "Content-Length"};
    server_.collectHeaders(headers, sizeof(headers) / sizeof(headers[0]));
    server_.on("/mcp", HTTP_ANY, [this]() { handleRequest(); });
    server_.begin();
    started_ = true;
    return true;
}

void AiConnectHTTP::loop() {
    if (started_) {
        server_.handleClient();
    }
}

bool AiConnectHTTP::authorized() {
    const String authorization = server_.header("Authorization");
    const size_t prefixLength = 7;
    if (!authorization.startsWith("Bearer ") || authorization.length() != prefixLength + token_.length()) {
        return false;
    }

    unsigned char difference = 0;
    for (size_t index = 0; index < token_.length(); ++index) {
        difference |= authorization[prefixLength + index] ^ token_[index];
    }
    return difference == 0;
}

void AiConnectHTTP::handleRequest() {
    // This LAN endpoint is for native MCP clients. Reject browser origins.
    if (server_.hasHeader("Origin")) {
        server_.send(403, "text/plain", "Origin not allowed.");
        return;
    }

    if (!authorized()) {
        server_.sendHeader("WWW-Authenticate", "Bearer");
        server_.send(401, "text/plain", "A device token is required.");
        return;
    }

    if (server_.method() != HTTP_POST) {
        server_.sendHeader("Allow", "POST");
        server_.send(405, "text/plain", "Use POST to send a JSON-RPC message.");
        return;
    }

    const String protocolVersion = server_.header("MCP-Protocol-Version");
    if (protocolVersion.length() && !AiConnectMCP::supportsProtocolVersion(protocolVersion.c_str())) {
        server_.send(400, "text/plain", "Unsupported MCP protocol version.");
        return;
    }

    String contentType = server_.header("Content-Type");
    const int parametersStart = contentType.indexOf(';');
    if (parametersStart >= 0) {
        contentType = contentType.substring(0, parametersStart);
    }
    contentType.trim();
    if (!contentType.equalsIgnoreCase("application/json")) {
        server_.send(415, "text/plain", "Use application/json.");
        return;
    }

    const String message = server_.arg("plain");
#if defined(ESP8266)
    // ESP8266WebServer excludes the raw body from args() and does not expose
    // clientContentLength(). It reads exactly the collected Content-Length.
    const String contentLength = server_.header("Content-Length");
    const bool invalidBody = server_.args() != 0 || !server_.hasArg("plain") ||
        message.isEmpty() || contentLength != String(message.length());
#else
    const bool invalidBody = server_.args() != 1 || !server_.hasArg("plain") ||
        server_.clientContentLength() <= 0 ||
        message.length() != static_cast<size_t>(server_.clientContentLength());
#endif
    if (invalidBody) {
        server_.send(400, "text/plain", "Send one JSON-RPC message in the request body.");
        return;
    }

    JsonDocument response;
    const auto status = mcp_.handleMessage(message, response);
    if (status == AiConnectMCP::MessageStatus::NoReply) {
        server_.send(202);
        return;
    }

    String body;
    serializeJson(response, body);
    server_.send(status == AiConnectMCP::MessageStatus::Invalid ? 400 : 200, "application/json", body);
}
