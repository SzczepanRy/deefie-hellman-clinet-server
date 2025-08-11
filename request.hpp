#include <iostream>
#include <string>

#pragma once
class Request {
  public:
  std::string TYPE;
  std::string DATA;

  void ParseReq(std::string req){
    size_t sepPos = req.find_first_of("::");
    TYPE = req.substr(0 , sepPos);
    DATA = req.substr(sepPos+2 , (req.length() - sepPos) -7);
//    std::cout<< "type "<< TYPE << " data " << DATA <<" \n";

  }

};
