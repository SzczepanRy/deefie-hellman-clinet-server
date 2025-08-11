#include <iostream>
#include <random>
#include <string>

#pragma once
class Hash {
  // might have to upgrade to longs lol
private:
  int Secret;
  int SecretHash;

public:
  int Base = 2; // base always 2 RFC 3526
  int Mod;      // this in listemer is fucked

  void Confirm(std::string data) {
    // ONLY FOR LISTINER
    size_t sepPos = data.find_first_of("||");
    int givenBase = std::stoi(data.substr(0, sepPos));
    int givenMod = std::stoi(data.substr(sepPos + 2, (data.length() - sepPos)));
    Base = givenBase;
    Mod = givenMod;
    /*
    std::cout << "sepPos: " << sepPos << "\n";
    std::cout << "givenBase: " << givenBase << "\n";
    std::cout << "givenMod: " << givenMod << "\n";

    std::cout << "base " << Base << " mod " << Mod << "\n";
    */
  };
  void GenerateSecret() {
    std::random_device rd;
    std::mt19937 gen(rd()); // Mersenne Twister engine

    std::uniform_int_distribution<> dist(2, 8);

    Secret = dist(gen);
    // std::cout << "Random number: " << Secret << std::endl;
  }
  const int getResult() {
    long long power = intPow(Base, Secret);
    const int result = power % Mod;
    return result;
  }

  void GenerateSecretHash(int afterMod) {
    // std::cout << "secrethash mod "<< afterMod<<" "<<Secret << "  " << Mod <<
    // "\n";
    long long power = intPow(afterMod, Secret);
    std::cout << " hash " << power % Mod << "\n";
    SecretHash = power % Mod;
  }

  long long intPow(int base, int exp) {
    long long result = 1;
    while (exp > 0) {
      if (exp % 2 == 1) { // if exp is odd
        result *= base;
      }
      base *= base;
      exp /= 2;
    }
    return result;
  }
  int GetSecretHash() { return SecretHash ;}

  void AssighnMod() {
    // only for "Client"
    std::cout << "give a big prime number\n";
    std::cin >> Mod;
  }

  std::string xorCipher(const std::string &input, int key) {
    std::string output = input;
    char k = static_cast<char>(key & 0xFF); // Use lowest byte of key
    for (char &c : output) {
      c ^= k;
    }
    return output;
  }
};
