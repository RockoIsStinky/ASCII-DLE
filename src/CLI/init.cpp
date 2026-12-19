#include "init.h"
#include <iostream>
#include <string>

Config Initializer::parse(int argc, char *argv[])
{
  if (argc < 9)
  {
    std::cout << "not enough parameters, init width height backgroundRed, backgroundGreen, backgroundBlue, textRed, textGreen, textBlue";
  }

  Config config;
  config.w = std::stoi(argv[0]);
  config.h = std::stoi(argv[1]);
  config.bR = std::stoi(argv[2]);
  config.bG = std::stoi(argv[3]);
  config.bB = std::stoi(argv[4]);
  config.tR = std::stoi(argv[5]);
  config.tG = std::stoi(argv[6]);
  config.tB = std::stoi(argv[7]);
  return config;
}