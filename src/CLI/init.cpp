#include "init.h"
#include <iostream>
#include <string>

Config Initializer::parse(int argc, char *argv[])
{

  if (argc != 3 && argc != 6 && argc != 9)
  { // cuz we passed argc - 1
    std::cerr << "invalid arugment, Try 'asii-dle help'.\n";
    std::exit(1);
  }
  Config config;
  try
  { // only 3 possible cases
    if (argc >= 3)
    {
      config.w = std::stoi(argv[0]);
      config.h = std::stoi(argv[1]);
    }
    if (argc >= 6)
    {
      config.bR = std::stoi(argv[2]);
      config.bG = std::stoi(argv[3]);
      config.bB = std::stoi(argv[4]);
    }
    if (argc >= 9)
    {
      config.tR = std::stoi(argv[5]);
      config.tG = std::stoi(argv[6]);
      config.tB = std::stoi(argv[7]);
    }
    config.outputPath = argv[argc - 1];
  }
  catch (const std::exception &)
  {
    std::cerr << "invalid arugment, Try 'asii-dle help'.\n";
    std::exit(1);
  }
  return config;
}