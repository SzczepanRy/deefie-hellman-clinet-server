#include "connecter.hpp"
#include "hash.hpp"
#include "request.hpp"
#include <iostream>
#include <string>
#include <winsock2.h>

class CRouter {

private:
  Request req;
  Connecter connecter;
  Hash &hash;

public:
  CRouter(const Request &r, const Connecter &c, Hash &h)
      : req(r), connecter(c), hash(h) {
    Serve();
  };

  void Serve() {
    if (req.TYPE == "CONFIRM") {
    } else if (req.TYPE == "MOD") {
      // std::cout<< "got moded: " << req.DATA <<"\n";
      hash.GenerateSecretHash(std::stoi(req.DATA));
      const int result = hash.getResult();
      std::string res = "MOD::" + std::to_string(result) + ":END:";
      connecter.SendRequest(res.c_str());

      //  hash.PrintSecretHash();
      return;
    } else if (req.TYPE == "DATA") {
      std::string decrypted = hash.xorCipher(req.DATA, hash.GetSecretHash());
      std::cout << "receved data : " << decrypted
                << " key " << hash.GetSecretHash() << "\n";

      if (decrypted == "chatInit") {
        std::string res = "DATA::chatInit:END:";
        connecter.SendRequest(res.c_str());
        return;
      }
      if (decrypted == "quit") {
        std::string res = "CLOSE::quit:END:";
        connecter.SendRequest(res.c_str());
      }

      std::string input;
      std::getline(std::cin, input);
      input = hash.xorCipher(input, hash.GetSecretHash());
      std::string result = "DATA::" + input + ":END:";
      input.clear();
      connecter.SendRequest(result.c_str());

      return;

    } else if (req.TYPE == "CLOSE") {
      // hecks the body for the right command after hash
      // connecter.SendRequest("CLOSE::socket terminated:END:");
      closesocket(connecter.listSocket);
      std::cout << "client socket terminated\n";

      return;
    } else {
      std::cout << "an Unknown type receved !!!!\n";
    }
  }
};
