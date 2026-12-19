#pragma once

struct Config
{
  int w = 150;
  int h = 150;

  int bR = 0;
  int bG = 0;
  int bB = 0;

  int tR = 255;
  int tG = 255;
  int tB = 255;
};

class Initializer
{
public:
  Config parse(int argc, char *argv[]);
};