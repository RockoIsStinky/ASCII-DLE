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
  int bCol[3];
  int tCol[3];

  std::string outputPath = "";
  std::string ramp = ""; // ramp saving :O
};

class Initializer
{
public:
  Config parse(int argc, char *argv[]);
  void parseCol(std::string ipt, int (&col)[3]);
  void getSize();
};

std::string loadRamp(const std::string &fallback);
void saveRamp(const std::string &ramp);