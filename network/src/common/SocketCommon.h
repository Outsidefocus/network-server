#ifndef SOCKET_COMMON_H
#define SOCKET_COMMON_H

#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <iostream>

#pragma comment(lib, "ws2_32.lib")

const int DEFAULT_PORT = 8080;
const int BUFFER_SIZE = 1024;

class SocketCommon {
protected:
    WSADATA wsaData{};
    bool initialized;

public:
    SocketCommon();
    virtual ~SocketCommon();

    bool initializeWinsock();
    void cleanupWinsock();
    bool isInitialized() const;

    static std::string getLastErrorString();
    static bool isValidPort(int port);

};

#endif // SOCKET_COMMON_H