#include "init.h"
#include <iostream>
#include <string>

Config Initializer::parse(int argc, char *argv[])
{

  Config config;
  try {
    if (argc >= 2){
        config.w = std::stoi(argv[0]);
        config.h = std::stoi(argv[1]);
    }
    if (argc >= 5){
        config.bR = std::stoi(argv[2]);
        config.bG = std::stoi(argv[3]);
        config.bB = std::stoi(argv[4]);
    }
    if (argc >= 8) {
      config.tR = std::stoi(argv[5]);
      config.tG = std::stoi(argv[6]);
      config.tB = std::stoi(argv[7]);
    }
  }catch(const std::exception &){
    std::cerr << "invalid arugment, Try 'asii-dle help'.\n";
    std::exit(1);
  }
  return config;
}