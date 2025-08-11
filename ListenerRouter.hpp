#include "hash.hpp"
#include "listener.hpp"
#include "request.hpp"
#include <iostream>
#include <string>
#include <winsock2.h>

class LRouter {
private:
  Request req;
  Listen listener;
  Hash &hash;

public:
  LRouter(const Request &r, const Listen &l, Hash &h)
      : req(r), listener(l), hash(h) {
    Serve();
  };

  void Serve() {
    if (req.TYPE == "CONFIRM") {
      // order matters !!!
      //
      hash.Confirm(req.DATA);

      hash.GenerateSecret();
      const int result = hash.getResult();
      std::string res = "MOD::" + std::to_string(result) + ":END:";
      // std::cout << "sending res : " << res << " \n";
      listener.SendResponse(res.c_str());
      return;
    } else if (req.TYPE == "MOD") {

      // std::cout << "receved req : " << req.DATA << " \n";
      hash.GenerateSecretHash(std::stoi(req.DATA)); // dangerous if not int

      std::string encrypted = hash.xorCipher("chatInit", hash.GetSecretHash());
      std::string res = "DATA::" + encrypted + ":END:";
      listener.SendResponse(res.c_str());
      return;

      // hash.PrintSecretHash();
    } else if (req.TYPE == "DATA") {
      std::string decrypted = hash.xorCipher(req.DATA, hash.GetSecretHash());
      std::cout << "receved data : " << decrypted
                << " key " << hash.GetSecretHash() << "\n";

      if (decrypted == "quit") {
        std::string res = "CLOSE::quit:END:";
        listener.SendResponse(res.c_str());
      }
      std::string input;
      std::getline(std::cin, input);
      input = hash.xorCipher(input, hash.GetSecretHash());
      std::string result = "DATA::" + input + ":END:";
      input.clear();
      listener.SendResponse(result.c_str());

      return;
    } else if (req.TYPE == "CLOSE") {
      // hecks the body for the right command after hash
      listener.SendResponse("CLOSE::socket terminated:END:");
      closesocket(listener.clientSocket);
      std::cout << "client socket terminated\n";
      return;
    } else {
      std::cout << "an Unknown type receved !!!!\n";
    }
  }
};
