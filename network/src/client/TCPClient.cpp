#include "TCPClient.h"
#include <sstream>

TCPClient::TCPClient() : clientSocket(INVALID_SOCKET), connected(false), port(DEFAULT_PORT), portSet(false) {}

TCPClient::~TCPClient() {
    disconnect();
}

bool TCPClient::setPort(const int newPort) {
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

bool TCPClient::setPortFromInput() {
    std::string input;
    int userPort;

    std::cout << "Enter server port (1-65535) or press Enter for default (" << DEFAULT_PORT << "): ";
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
        return setPort(userPort);
    } catch (const std::exception& e) {
        std::cerr << "Invalid input. Please enter a valid number." << std::endl;
        return false;
    }
}

bool TCPClient::setServerAddressFromInput() {
    std::string input;

    std::cout << "Enter server IP address (or press Enter for localhost): ";
    std::getline(std::cin, input);

    if (input.empty()) {
        serverIP = "127.0.0.1";
        std::cout << "Using localhost: 127.0.0.1" << std::endl;
    } else {
        serverIP = input;
        std::cout << "Server IP set to: " << serverIP << std::endl;
    }

    std::cout << "done" << std::endl;
    return true;
}

bool TCPClient::connectToServer(const std::string& serverIP, int port) {
    this->serverIP = serverIP;
    this->port = port;
    this->portSet = true;

    return connectToServer();
}

bool TCPClient::connectToServer() {
    if (!initializeWinsock()) {
        return false;
    }

    // Create socket
    clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << getLastErrorString() << std::endl;
        cleanupWinsock();
        return false;
    }

    // Connect to server
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    if (inet_pton(AF_INET, serverIP.c_str(), &serverAddr.sin_addr) <= 0) {
        std::cerr << "Invalid server IP address" << std::endl;
        closesocket(clientSocket);
        cleanupWinsock();
        return false;
    }
    serverAddr.sin_port = htons(port);

    if (connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Connection failed: " << getLastErrorString() << std::endl;
        closesocket(clientSocket);
        cleanupWinsock();
        return false;
    }

    connected = true;
    std::cout << "Connected to server: " << serverIP << ":" << port << std::endl;
    std::cout << "done" << std::endl;
    return true;
}

bool TCPClient::sendMessage(const std::string& message) const {
    if (!connected) return false;

    const int bytesSent = send(clientSocket, message.c_str(), message.length(), 0);
    if (bytesSent == SOCKET_ERROR) {
        std::cerr << "Send failed: " << getLastErrorString() << std::endl;
        return false;
    }

    return true;
}

std::string TCPClient::receiveMessage() {
    if (!connected) return "";

    char buffer[BUFFER_SIZE];
    const int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);

    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        return std::string(buffer);
    } else if (bytesReceived == 0) {
        std::cout << "Server disconnected" << std::endl;
        disconnect();
    } else {
        const int error = WSAGetLastError();
        if (error != WSAEWOULDBLOCK) {
            std::cerr << "Receive failed: " << getLastErrorString() << std::endl;
            disconnect();
        }
    }

    return "";
}

void TCPClient::disconnect() {
    if (clientSocket != INVALID_SOCKET) {
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }
    connected = false;
    cleanupWinsock();
}

bool TCPClient::isConnected() const {
    return connected;
}

std::string TCPClient::getServerInfo() const {
    return serverIP + ":" + std::to_string(port);
}

int TCPClient::getPort() const {
    return port;
}

bool TCPClient::isPortSet() const {
    return portSet;
}