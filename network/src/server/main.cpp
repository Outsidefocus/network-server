#include "TCPServer.h"
#include <iostream>
#include <csignal>
#include <string>

TCPServer* g_server = nullptr;

void signalHandler(int signal) {
    std::cout << "\nShutting down server..." << std::endl;
    if (g_server) {
        g_server->stop();
    }
    exit(0);
}

int main(const int argc, char* argv[]) {
    TCPServer server;
    g_server = &server;

    // Set up signal handling for graceful shutdown
    signal(SIGINT, signalHandler);

    // Check command line arguments first
    if (argc > 1) {
        const int port = std::atoi(argv[1]);
        if (server.setPort(port)) {
            // Port set successfully, "done" already printed in setPort()
            if (server.start()) {
                // "done" already printed in start()
                std::cout << "\nServer is running. Press Ctrl+C to stop." << std::endl;
                server.acceptClients();
            }
        } else {
            std::cerr << "Failed to set port. Exiting." << std::endl;
            return 1;
        }
    } else {
        // Interactive port input
        std::cout << "=== TCP Server Configuration ===" << std::endl;

        // Get port from user input
        if (!server.setPortFromInput()) {
            std::cerr << "Failed to set port. Exiting." << std::endl;
            return 1;
        }

        // Start the server
        if (server.start()) {
            std::cout << "\nServer is running on port " << server.getPort() << std::endl;
            std::cout << "Press Ctrl+C to stop." << std::endl;
            server.acceptClients();
        } else {
            std::cerr << "Failed to start server. Exiting." << std::endl;
            return 1;
        }
    }
    
    return 0;
}