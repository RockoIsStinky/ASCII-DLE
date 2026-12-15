#pragma once
#include <termios.h>

class Input
{
public:
  Input();
  ~Input(); // im larping i have no idea what this does

  char getIpt();

private:
  termios settings;
  bool init = false;
};