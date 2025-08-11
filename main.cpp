#include "ConnRouter.hpp"
#include "ListenerRouter.hpp"
#include "connecter.hpp"
#include "hash.hpp"
#include "listener.hpp"
#include "request.hpp"
#include "ui.hpp"
#include <iostream>
#include <string>
#include <thread>

int main() {
  UI ui;
  ui.getUserData();

  if (ui.Listen == true) {

    Listen listener;
    listener.Init(ui.PORT);
    listener.acceptClient();

    Hash hash;

    while (true) {
      std::string requestBuffer;
      char buffer[1024] = {};
      while (true) {
        int bytesReceived =
            recv(listener.clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesReceived <= 0) {
          break; // client disconnected or error
        }
        requestBuffer.append(buffer, bytesReceived);
        if (requestBuffer.find(":END:") != std::string::npos) {
          std::cout << "full request received\n";
          break; // full request received
        }
      }
      //std::cout << requestBuffer << "\n";

      Request R;
      R.ParseReq(requestBuffer);
      // this lears he hash
      LRouter router(R, listener, hash);
    }
  } else if (ui.Connect == true) {

    Connecter connecter;
    connecter.Init(ui.DestIP, ui.PORT);

    Hash hash;
    // order matters!!
    hash.AssighnMod();
    hash.GenerateSecret();

    // send initial data
    std::string req = "CONFIRM::" + std::to_string(hash.Base) + "||" +
                      std::to_string(hash.Mod) + ":END:";
    connecter.SendRequest(req.c_str());

    while (true) {
      std::string requestBuffer;
      char buffer[1024] = {};
      while (true) {
        int bytesReceived =
            recv(connecter.listSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesReceived <= 0) {
          break; // client disconnected or error
        }
        requestBuffer.append(buffer, bytesReceived);
        if (requestBuffer.find(":END:") != std::string::npos) {
          std::cout << "full request received\n";
          break; // full request received
        }
      }
      //std::cout << requestBuffer << "\n";

      Request R;
      R.ParseReq(requestBuffer);
      CRouter router(R, connecter, hash);
    }

  } else {
    std::cout << "NO ROLE SELECTED \n";
    abort();
  }

  return 0;
}
