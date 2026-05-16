#include "SocketCommon.h"

SocketCommon::SocketCommon() : initialized(false) {}

SocketCommon::~SocketCommon() {
    if (initialized) {
        cleanupWinsock();
    }
}

bool SocketCommon::initializeWinsock() {
    const int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cerr << "WSAStartup failed with error: " << result << std::endl;
        return false;
    }
    initialized = true;
    return true;
}

void SocketCommon::cleanupWinsock() {
    if (initialized) {
        WSACleanup();
        initialized = false;
    }
}

bool SocketCommon::isInitialized() const {
    return initialized;
}

std::string SocketCommon::getLastErrorString() {
    const int error = WSAGetLastError();
    char* msg = nullptr;
    FormatMessage(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
        nullptr,
        error,
        0,
        reinterpret_cast<LPSTR>(&msg),
        0,
        nullptr
        );
    
    std::string result = msg ? msg : "Unknown error";
    LocalFree(msg);
    return result;
}

bool SocketCommon::isValidPort(const int port) {
     return port > 0 && port <= 65535;
}
