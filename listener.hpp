#include <cstring>
#include <iostream>
#include <string>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib") // Link against Winsock library
#pragma once

class Listen {
public:
  WSADATA wsaData;
  sockaddr_in serverAddr{};
  sockaddr_in clientAddr{};
  int clientSize = sizeof(clientAddr);
  SOCKET serverSocket;
  SOCKET clientSocket;

  void Init(int port) {
    std::cout << "init started\n";
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
      std::cerr << "WSAStartup failed\n";
      abort();
    }

    this->serverSocket = this->createTcpSocket();

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    serverAddr.sin_port = htons(port);
    BindSocket();
    ListenSocket();
  }

  SOCKET createTcpSocket() {
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
      std::cerr << "Socket creation failed: " << WSAGetLastError() << "\n";
      WSACleanup();
      abort();
    }
    return serverSocket;
    std::cout << "created tcp serverSocket\n";
  }

  void BindSocket() {
    if (bind(serverSocket, (SOCKADDR *)&serverAddr, sizeof(serverAddr)) ==
        SOCKET_ERROR) {
      std::cerr << "Bind failed: " << WSAGetLastError() << "\n";
      closesocket(serverSocket);
      WSACleanup();
      abort();
    }
  }
  void ListenSocket() {
    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
      std::cerr << "Listen failed: " << WSAGetLastError() << "\n";
      closesocket(serverSocket);
      WSACleanup();
      abort();
    }
    std::cout << "listening on chosen port \n";
  }

  void acceptClient() {
    this->clientSocket =
        accept(serverSocket, (SOCKADDR *)&clientAddr, &clientSize);
    if (this->clientSocket == INVALID_SOCKET) {
      std::cerr << "Accept failed: " << WSAGetLastError() << "\n";
      closesocket(serverSocket);
      WSACleanup();
      abort();
    }
    std::cout << "Client connected.\n";
  }



  void SendResponse(const char *res) {
    int result = send(clientSocket, res, strlen(res), 0);
    if (result == SOCKET_ERROR) {
      std::cerr << "Send failed: " << WSAGetLastError() << "\n";
      closesocket(clientSocket);
    } else {
      std::cout << "Sent ,wait for response.\n";
    }
  }
};
