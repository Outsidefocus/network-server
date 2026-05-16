# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -std=c++11 -I$(SRC_DIR)
LDFLAGS = -lws2_32

# Directories
SRC_DIR = src
BUILD_DIR = build
COMMON_DIR = $(SRC_DIR)/common
SERVER_DIR = $(SRC_DIR)/server
CLIENT_DIR = $(SRC_DIR)/client

# Target executables
SERVER_TARGET = $(BUILD_DIR)/server.exe
CLIENT_TARGET = $(BUILD_DIR)/client.exe

# Source files
COMMON_SRC = $(COMMON_DIR)/SocketCommon.cpp
SERVER_SRC = $(SERVER_DIR)/TCPServer.cpp $(SERVER_DIR)/main.cpp
CLIENT_SRC = $(CLIENT_DIR)/TCPClient.cpp $(CLIENT_DIR)/main.cpp

# Object files
COMMON_OBJ = $(BUILD_DIR)/SocketCommon.o
SERVER_OBJ = $(BUILD_DIR)/TCPServer.o $(BUILD_DIR)/server_main.o
CLIENT_OBJ = $(BUILD_DIR)/TCPClient.o $(BUILD_DIR)/client_main.o

# Colors for output
GREEN = \033[0;32m
RED = \033[0;31m
YELLOW = \033[1;33m
NC = \033[0m

.PHONY: all clean run-server run-client help test rebuild

# Default target
all: directories $(SERVER_TARGET) $(CLIENT_TARGET)
	@echo "$(GREEN)✓ Build complete!$(NC)"
	@echo "$(YELLOW)Run 'make run-server' to start the server$(NC)"
	@echo "$(YELLOW)Run 'make run-client' to start the client$(NC)"

# Create build directory
directories:
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)

# Link server executable
$(SERVER_TARGET): $(COMMON_OBJ) $(SERVER_OBJ)
	@echo "$(GREEN)Linking server...$(NC)"
	$(CXX) $^ -o $@ $(LDFLAGS)
	@echo "$(GREEN)✓ Server built: $@$(NC)"

# Link client executable
$(CLIENT_TARGET): $(COMMON_OBJ) $(CLIENT_OBJ)
	@echo "$(GREEN)Linking client...$(NC)"
	$(CXX) $^ -o $@ $(LDFLAGS)
	@echo "$(GREEN)✓ Client built: $@$(NC)"

# Compile common objects
$(BUILD_DIR)/SocketCommon.o: $(COMMON_DIR)/SocketCommon.cpp $(COMMON_DIR)/SocketCommon.h
	@echo "$(GREEN)Compiling SocketCommon...$(NC)"
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile server objects
$(BUILD_DIR)/TCPServer.o: $(SERVER_DIR)/TCPServer.cpp $(SERVER_DIR)/TCPServer.h $(COMMON_DIR)/SocketCommon.h
	@echo "$(GREEN)Compiling TCPServer...$(NC)"
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/server_main.o: $(SERVER_DIR)/main.cpp $(SERVER_DIR)/TCPServer.h
	@echo "$(GREEN)Compiling server main...$(NC)"
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile client objects
$(BUILD_DIR)/TCPClient.o: $(CLIENT_DIR)/TCPClient.cpp $(CLIENT_DIR)/TCPClient.h $(COMMON_DIR)/SocketCommon.h
	@echo "$(GREEN)Compiling TCPClient...$(NC)"
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/client_main.o: $(CLIENT_DIR)/main.cpp $(CLIENT_DIR)/TCPClient.h
	@echo "$(GREEN)Compiling client main...$(NC)"
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Build shortcuts
server: directories $(SERVER_TARGET)
	@echo "$(GREEN)✓ Server built$(NC)"

client: directories $(CLIENT_TARGET)
	@echo "$(GREEN)✓ Client built$(NC)"

# Run server (interactive port input)
run-server: $(SERVER_TARGET)
	@echo "$(GREEN)Starting TCP Server...$(NC)"
	@echo "$(YELLOW)You can enter a custom port or press Enter for default (8080)$(NC)"
	$(SERVER_TARGET)

# Run server with specific port
run-server-port: $(SERVER_TARGET)
	@echo "$(GREEN)Starting TCP Server on port $(PORT)...$(NC)"
	$(SERVER_TARGET) $(PORT)

# Run client (interactive mode)
run-client: $(CLIENT_TARGET)
	@echo "$(GREEN)Starting TCP Client...$(NC)"
	@echo "$(YELLOW)You can enter server IP and port interactively$(NC)"
	$(CLIENT_TARGET)

# Run client with specific server and port
run-client-args: $(CLIENT_TARGET)
	@echo "$(GREEN)Starting TCP Client connecting to $(SERVER):$(PORT)...$(NC)"
	$(CLIENT_TARGET) $(SERVER) $(PORT)

# Quick test with default settings
quick-test: $(SERVER_TARGET) $(CLIENT_TARGET)
	@echo "$(GREEN)Running quick test...$(NC)"
	@echo "$(YELLOW)Starting server in background...$(NC)"
	@start /B $(SERVER_TARGET) 8080
	@timeout /t 2 /nobreak > nul
	@echo "$(YELLOW)Running client test...$(NC)"
	@echo "Hello Server" | $(CLIENT_TARGET) 127.0.0.1 8080
	@echo "$(GREEN)Test completed$(NC)"

# Clean build files
clean:
	@echo "$(RED)Cleaning build files...$(NC)"
	@if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
	@echo "$(GREEN)✓ Clean complete$(NC)"

# Clean and rebuild
rebuild: clean all
	@echo "$(GREEN)✓ Rebuild complete$(NC)"

# Help
help:
	@echo "$(GREEN)=== TCP Sockets Project - Make Commands ===$(NC)"
	@echo ""
	@echo "$(YELLOW)Build Commands:$(NC)"
	@echo "  make all           - Build both server and client"
	@echo "  make server        - Build only server"
	@echo "  make client        - Build only client"
	@echo "  make clean         - Remove build files"
	@echo "  make rebuild       - Clean and rebuild everything"
	@echo ""
	@echo "$(YELLOW)Run Commands:$(NC)"
	@echo "  make run-server    - Run server (interactive port input)"
	@echo "  make run-server-port PORT=9090 - Run server on specific port"
	@echo "  make run-client    - Run client (interactive mode)"
	@echo "  make run-client-args SERVER=127.0.0.1 PORT=8080 - Run client with args"
	@echo ""
	@echo "$(YELLOW)Testing:$(NC)"
	@echo "  make quick-test    - Quick test with default settings"
	@echo ""
	@echo "$(YELLOW)Examples:$(NC)"
	@echo "  make run-server-port PORT=9090"
	@echo "  make run-client-args SERVER=192.168.1.100 PORT=9090"
	@echo "  make quick-test"