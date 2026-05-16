#include "TCPServer.h"
#include <algorithm>
#include <sstream>

TCPServer::TCPServer() : serverSocket(INVALID_SOCKET), isRunning(false), port(DEFAULT_PORT), portSet(false) {}

TCPServer::~TCPServer() {
    stop();
}

bool TCPServer::setPort(const int newPort) {
    if (!isValidPort(newPort)) {
        std::cerr << "Invalid port number: " << newPort << ". Port must be between 1 and 65535." << std::endl;
        return false;
    }

    port = newPort;
    portSet = true;
    std::cout << "Port set to: " << port << std::endl;
    std::cout << "done" << std::endl;
    return true;
}

bool TCPServer::setPortFromInput() {
    std::string input;
    int userPort;

    std::cout << "Enter port number (1-65535) or press Enter for default (" << DEFAULT_PORT << "): ";
    std::getline(std::cin, input);

    if (input.empty()) {
        port = DEFAULT_PORT;
        portSet = false;
        std::cout << "Using default port: " << port << std::endl;
        std::cout << "done" << std::endl;
        return true;
    }

    try {
        userPort = std::stoi(input);
        if (setPort(userPort)) {
            return true;
        }
        return false;
    } catch (const std::exception& e) {
        std::cerr << "Invalid input. Please enter a valid number." << std::endl;
        return false;
    }
}

bool TCPServer::start() {
    return start(port);
}

bool TCPServer::start(int port) {
    this->port = port;
    this->portSet = true;

    if (!initializeWinsock()) {
        return false;
    }

    // Create socket
    serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << getLastErrorString() << std::endl;
        cleanupWinsock();
        return false;
    }

    // Bind socket
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed: " << getLastErrorString() << std::endl;
        closesocket(serverSocket);
        cleanupWinsock();
        return false;
    }

    // Listen
    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "Listen failed: " << getLastErrorString() << std::endl;
        closesocket(serverSocket);
        cleanupWinsock();
        return false;
    }

    isRunning = true;
    std::cout << "Server started successfully on port " << port << std::endl;
    std::cout << "done" << std::endl;
    return true;
}

void TCPServer::handleClient(const SOCKET clientSocket, const sockaddr_in clientAddr) const {
    char buffer[BUFFER_SIZE];
    char clientIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, INET_ADDRSTRLEN);
    const int clientPort = ntohs(clientAddr.sin_port);

    std::cout << "Client connected: " << clientIP << ":" << clientPort << std::endl;

    while (isRunning) {
        const int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);

        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            std::cout << "Received from " << clientIP << ":" << clientPort << " - " << buffer << std::endl;

            // Echo back to client
            send(clientSocket, buffer, bytesReceived, 0);

        } else if (bytesReceived == 0) {
            std::cout << "Client disconnected: " << clientIP << ":" << clientPort << std::endl;
            break;
        } else {
            const int error = WSAGetLastError();
            if (error != WSAEWOULDBLOCK) {
                std::cerr << "Recv error from " << clientIP << ":" << clientPort
                         << " - " << getLastErrorString() << std::endl;
                break;
            }
        }
    }

    closesocket(clientSocket);
    std::cout << "Connection closed: " << clientIP << ":" << clientPort << std::endl;
}

void TCPServer::acceptClients() {
    while (isRunning) {
        sockaddr_in clientAddr;
        int clientAddrSize = sizeof(clientAddr);

        SOCKET clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &clientAddrSize);
        if (clientSocket == INVALID_SOCKET) {
            if (isRunning) {
                std::cerr << "Accept failed: " << getLastErrorString() << std::endl;
            }
            continue;
        }

        // Handle each client in a separate thread
        clientThreads.emplace_back(&TCPServer::handleClient, this, clientSocket, clientAddr);
    }

    // Wait for all client threads to finish
    for (auto& thread : clientThreads) {
        if (thread.joinable()) {
            thread.join();
        }
    }
}

void TCPServer::stop() {
    isRunning = false;
    if (serverSocket != INVALID_SOCKET) {
        closesocket(serverSocket);
        serverSocket = INVALID_SOCKET;
    }
    cleanupWinsock();
    std::cout << "Server stopped" << std::endl;
}

bool TCPServer::isRunning_() const {
    return isRunning;
}

int TCPServer::getPort() const {
    return port;
}

bool TCPServer::isPortSet() const {
    return portSet;
}

void TCPServer::broadcastMessage(const std::string& message, SOCKET excludeSocket) {
    // This would require keeping track of all connected clients
    // Implement as needed for chat server functionality
}