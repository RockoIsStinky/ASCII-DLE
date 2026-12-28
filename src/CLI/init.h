#pragma once
#include <string>
#include <string_view>
#include <fstream>
#include <cstdlib>
#include <filesystem>
#include <exception>
struct Config
{
  int w = 150;
  int h = 150;

  // -1 = native theme colors WOOOOOOOO
  int bR = -1;
  int bG = -1;
  int bB = -1;

  int tR = -1;
  int tG = -1;
  int tB = -1;

  std::string outputPath = "";
  std::string ramp = ""; // ramp saving :O
};

class Initializer
{
public:
  Config parse(int argc, char *argv[]);
  void getSize();
};

std::string loadRamp(const std::string &fallback);
void saveRamp(const std::string &ramp);