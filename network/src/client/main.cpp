#include "TCPClient.h"
#include <iostream>
#include <string>

void printMenu() {
    std::cout << "\n=== TCP Client Menu ===" << std::endl;
    std::cout << "1. Send message" << std::endl;
    std::cout << "2. Receive message" << std::endl;
    std::cout << "3. Send and receive (echo)" << std::endl;
    std::cout << "4. Disconnect" << std::endl;
    std::cout << "5. Exit" << std::endl;
    std::cout << "Choice: ";
}

int main(const int argc, char* argv[]) {
    TCPClient client;

    std::cout << "=== TCP Client Configuration ===" << std::endl;

    // Parse command line arguments
    if (argc > 2) {
        // Both IP and port provided
        const std::string serverIP = argv[1];
        const int port = std::atoi(argv[2]);

        std::cout << "Using command line arguments:" << std::endl;
        std::cout << "Server IP: " << serverIP << std::endl;
        if (client.setPort(port)) {
            std::cout << "Connecting to server..." << std::endl;
            if (client.connectToServer(serverIP, port)) {
                // "done" already printed in connectToServer()
                // Continue to main menu
            } else {
                std::cerr << "Failed to connect to server" << std::endl;
                return 1;
            }
        } else {
            return 1;
        }
    } else if (argc > 1) {
        // Only IP provided
        std::string serverIP = argv[1];

        std::cout << "Server IP: " << serverIP << std::endl;
        if (client.setPortFromInput()) {
            std::cout << "Connecting to " << serverIP << ":" << client.getPort() << "..." << std::endl;
            if (client.connectToServer(serverIP, client.getPort())) {
                // "done" already printed
            } else {
                std::cerr << "Failed to connect to server" << std::endl;
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        // Interactive mode - get both IP and port
        if (!client.setServerAddressFromInput()) {
            return 1;
        }

        if (!client.setPortFromInput()) {
            return 1;
        }

        std::cout << "\nConnecting to " << client.getServerInfo() << "..." << std::endl;
        if (!client.connectToServer()) {
            std::cerr << "Failed to connect to server" << std::endl;
            return 1;
        }
    }

    // Main interactive menu
    int choice;
    std::string message;

    while (client.isConnected()) {
        printMenu();
        std::cin >> choice;
        std::cin.ignore(); // Clear the newline

        switch (choice) {
            case 1: // Send message
                std::cout << "Enter message to send: ";
                std::getline(std::cin, message);
                if (client.sendMessage(message)) {
                    std::cout << "Message sent successfully" << std::endl;
                    std::cout << "done" << std::endl;
                } else {
                    std::cout << "Failed to send message" << std::endl;
                }
                break;

            case 2: // Receive message
                {
                    std::string received = client.receiveMessage();
                    if (!received.empty()) {
                        std::cout << "Received: " << received << std::endl;
                        std::cout << "done" << std::endl;
                    }
                }
                break;

            case 3: // Send and receive (echo)
                std::cout << "Enter message to echo: ";
                std::getline(std::cin, message);
                if (client.sendMessage(message)) {
                    std::string response = client.receiveMessage();
                    if (!response.empty()) {
                        std::cout << "Echo response: " << response << std::endl;
                        std::cout << "done" << std::endl;
                    }
                }
                break;

            case 4: // Disconnect
                client.disconnect();
                std::cout << "Disconnected from server" << std::endl;
                std::cout << "done" << std::endl;
                break;

            case 5: // Exit
                std::cout << "Exiting..." << std::endl;
                client.disconnect();
                std::cout << "done" << std::endl;
                return 0;
                
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }
    
    return 0;
}