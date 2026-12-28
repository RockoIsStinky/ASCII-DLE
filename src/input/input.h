#pragma once
#include <termios.h>

struct IptEvent
{
  char key = '\0';
  int x = -1;
  int y = -1;
  int scrollX = 0;
  int scrollY = 0;
  int bottom = -1;
  bool isMouse = false;
  bool pressed = false;
  bool released = false;
};

class Input
{
public:
  Input() = default;
  ~Input(); // im larping i have no idea what this does

  IptEvent getIpt();
  void disableRaw();
  void enableRaw();
  void initInput();

private:
  termios settings;
  termios raw;

  char rawBuffer[1024];
  int bufferLen = 0;
  int bufferPos = 0;
  bool nextChar(char &out);
  bool init = false;
};
