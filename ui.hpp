#include <iostream>
#include <string>
//onlu one instance of this else fucked
class UI {
public:
  bool Listen;
  bool Connect;
  int PORT;
  std::string DestIP;

  void getUserData() {
    //the data defined in here shoud use some formating ...
    std::cout << "listen or connect (L|C)\n";
    std::string choice;
    std::cin >> choice;
    std::cout << "chose " << choice << " len " << choice.length() << "\n";

    if (choice == "L" || choice == "l" || choice == "listen" ||
        choice == "Listen") {
      Listen = true;
      Connect = false;
      std::cout << "chose a port for the connection \n";
      std::cin >> PORT;
      std::cout << "chose port "<<PORT<<"\n";


      // make a website that shows the open ports

    } else if (choice == "C" || choice == "c" || choice == "connect" ||
               choice == "Connect") {
      Listen = false;
      Connect = true;
      std::cout << "chose a port for the connection \n";
      std::cin >> PORT;
      std::cout << "chose port "<<PORT<<"\n";

      std::cout << "chose a IP addres of desired client\n";
      std::cin >> DestIP;
      std::cout << "chose IP "<<DestIP<<"\n";

    } else {
      std::cout << "incorrect input \n";
      abort();
    }

  }
};
