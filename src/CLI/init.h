#pragma once
#include <string>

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
};

class Initializer
{
public:
  Config parse(int argc, char *argv[]);
  bool inTerminal(int w, int h);
};