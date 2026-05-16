#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include "../common/SocketCommon.h"
#include <vector>
#include <thread>
#include <atomic>

class TCPServer final : public SocketCommon {
private:
    SOCKET serverSocket;
    std::atomic<bool> isRunning;
    std::vector<std::thread> clientThreads;
    int port;
    bool portSet;  // Track if port was set by user

    void handleClient(SOCKET clientSocket, sockaddr_in clientAddr) const;

public:
    TCPServer();
    ~TCPServer() override;

    // Method to set port from user input
    bool setPort(int newPort);
    bool setPortFromInput();

    bool start();
    bool start(int port);
    void stop();
    void acceptClients();
    bool isRunning_() const;
    int getPort() const;
    bool isPortSet() const;

    static void broadcastMessage(const std::string& message, SOCKET excludeSocket = INVALID_SOCKET);
};

#endif // TCP_SERVER_H