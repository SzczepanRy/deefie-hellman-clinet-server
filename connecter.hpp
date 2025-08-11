#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib") // Link against Winsock library
#pragma once

class Connecter {
public:
  WSADATA wsaData;
  sockaddr_in listAddr{};
  SOCKET listSocket;

  std::string Host;
  int Port;

  void Init(std::string host, int port) {
    std::cout << "connection init started\n";
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
      std::cerr << "WSAStartup failed\n";
      abort();
    }

    Host = host;
    Port = port;

    std::cout << "host " << Host << " port " << Port << "\n";

    listSocket = this->createTcpSocket();

    listAddr.sin_family = AF_INET;
    listAddr.sin_port = htons(Port);

    if (inet_pton(AF_INET, Host.c_str(), &listAddr.sin_addr) != 1) {
      std::cerr << "Invalid IP address format\n";
    }
    if (listSocket == INVALID_SOCKET) {
      std::cerr << "Socket is invalid before connect()\n";
      WSACleanup();
      abort();
    }

    connectToListener();
  }
  void connectToListener() {
    if (connect(listSocket, (SOCKADDR *)&listAddr, sizeof(listAddr)) ==
        SOCKET_ERROR) {
      int err = WSAGetLastError();
      std::cerr << "Connection failed with error: " << err << "\n";
      closesocket(listSocket);
      WSACleanup();
      abort();
    }
  }

  SOCKET createTcpSocket() {
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
      std::cerr << "Socket creation failed: " << WSAGetLastError() << "\n";
      WSACleanup();
      abort();
    }
    std::cout << "created tcp serverSocket\n";
    return serverSocket;
  }

  void SendRequest(const char *req) {
    int result = send(listSocket, req, strlen(req), 0);
    if (result == SOCKET_ERROR) {
      std::cerr << "Send failed: " << WSAGetLastError() << "\n";
      closesocket(listSocket);
    } else {
      std::cout << "Sent ,wait for response.\n";
    }
  }
};
