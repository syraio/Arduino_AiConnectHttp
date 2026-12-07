#include "AiConnectHTTP.h"

AiConnectHTTP::AiConnectHTTP(AiConnect& tools, uint16_t port)
    : _tools(tools), _server(port) {
}

bool AiConnectHTTP::begin(const char* token) {
    if (_started || token == nullptr || strlen(token) < 32) {
        return false;
    }

    _token = token;
    if (_token != token) {
        return false;
    }

    const char* headers[] = {"Authorization", "Origin", "MCP-Protocol-Version", "Content-Type"};
    _server.collectHeaders(headers, sizeof(headers) / sizeof(headers[0]));
    _server.on("/mcp", HTTP_ANY, [this]() { handleRequest(); });
    _server.begin();
    _started = true;
    return true;
}

void AiConnectHTTP::loop() {
    if (_started) {
        _server.handleClient();
    }
}

bool AiConnectHTTP::authorized() {
    const String authorization = _server.header("Authorization");
    const size_t prefixLength = 7;
    if (!authorization.startsWith("Bearer ") || authorization.length() != prefixLength + _token.length()) {
        return false;
    }

    unsigned char difference = 0;
    for (size_t index = 0; index < _token.length(); ++index) {
        difference |= authorization[prefixLength + index] ^ _token[index];
    }
    return difference == 0;
}

void AiConnectHTTP::handleRequest() {
    // This LAN endpoint is for native MCP clients. Reject browser origins.
    if (_server.hasHeader("Origin")) {
        _server.send(403, "text/plain", "Origin not allowed.");
        return;
    }

    if (!authorized()) {
        _server.sendHeader("WWW-Authenticate", "Bearer");
        _server.send(401, "text/plain", "A device token is required.");
        return;
    }

    if (_server.method() != HTTP_POST) {
        _server.sendHeader("Allow", "POST");
        _server.send(405, "text/plain", "Use POST to send a JSON-RPC message.");
        return;
    }

    const String protocolVersion = _server.header("MCP-Protocol-Version");
    if (protocolVersion.length() && !AiConnect::supportsProtocolVersion(protocolVersion.c_str())) {
        _server.send(400, "text/plain", "Unsupported MCP protocol version.");
        return;
    }

    String contentType = _server.header("Content-Type");
    const int parametersStart = contentType.indexOf(';');
    if (parametersStart >= 0) {
        contentType = contentType.substring(0, parametersStart);
    }
    contentType.trim();
    if (!contentType.equalsIgnoreCase("application/json")) {
        _server.send(415, "text/plain", "Use application/json.");
        return;
    }

    const String message = _server.arg("plain");
    if (_server.args() != 1 || !_server.hasArg("plain") || _server.clientContentLength() <= 0 ||
        message.length() != static_cast<size_t>(_server.clientContentLength())) {
        _server.send(400, "text/plain", "Send one JSON-RPC message in the request body.");
        return;
    }

    JsonDocument response;
    const auto status = _tools.handleMessage(message, response);
    if (status == AiConnect::MessageStatus::NoReply) {
        _server.send(202);
        return;
    }

    String body;
    serializeJson(response, body);
    _server.send(status == AiConnect::MessageStatus::Invalid ? 400 : 200, "application/json", body);
}
