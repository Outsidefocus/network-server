#ifndef TCP_CLIENT_H
#define TCP_CLIENT_H

#include "../common/SocketCommon.h"
#include <string>

class TCPClient final : public SocketCommon {
private:
    SOCKET clientSocket;
    bool connected;
    std::string serverIP;
    int port;
    bool portSet;  // Track if port was set by user

public:
    TCPClient();
    ~TCPClient();

    // Method to set port from user input
    bool setPort(int newPort);
    bool setPortFromInput();
    bool setServerAddressFromInput();

    bool connectToServer(const std::string& serverIP, int port = DEFAULT_PORT);
    bool connectToServer();
    void disconnect();

    bool sendMessage(const std::string& message) const;
    std::string receiveMessage();

    bool isConnected() const;
    std::string getServerInfo() const;
    int getPort() const;
    bool isPortSet() const;
};

#endif // TCP_CLIENT_H