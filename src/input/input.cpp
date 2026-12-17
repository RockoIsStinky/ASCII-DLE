#include "input.h"
#include <iostream>
#include <termios.h>

#include <unistd.h>

Input::Input()
{
  // init i took from some random stack overflow forum
  if (tcgetattr(STDIN_FILENO, &settings) == -1)
    return;
  termios raw = settings;
  raw.c_lflag &= ~(ICANON | ECHO);
  // read one char at a time
  raw.c_cc[VMIN] = 1;
  raw.c_cc[VTIME] = 0;

  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1)
    return;
  init = true;
  std::cout << "\033[?1000h"
            << "\033[?1002h"
            << "\033[?1003h"
            << "\033[?1006h"

            << std::flush; // bullshit i dont know what im doing
}

Input::~Input()
{ // destructor
  std::cout << "\033[?1006l"
            << "\033[?1003l"
            << "\033[?1002l"
            << "\033[?1000l"

            << std::flush;
  if (init)
    tcsetattr(STDIN_FILENO, TCSANOW, &settings);
}
IptEvent Input::getIpt()
{                       // input parser
  IptEvent event = {0}; // rst
  char key;
  if (read(STDIN_FILENO, &key, 1) != 1)
    return event;
  if (key != '\033') // escape key
  {
    event.key = key;
    return event;
  }
  char ipt[2];
  if (read(STDIN_FILENO, &ipt[0], 1) != 1 ||
      read(STDIN_FILENO, &ipt[1], 1) != 1)
    return event;

  if (ipt[1] == '<')
  {
    char buffer[32];
    int i = 0;
    while (i < 31 && read(STDIN_FILENO, &buffer[i], 1) == 1)
    {
      if (buffer[i] == 'M' || buffer[i] == 'm')
        break;
      i++;
    }

    char action = buffer[i];
    buffer[i] = '\0';
    int btn = 0;
    if (sscanf(buffer, "%d;%d;%d", &btn, &event.x, &event.y) == 3)
    {
      event.isMouse = true;
      bool scrollin = (btn & 64) != 0;
      event.pressed = (action == 'M') && ((btn & 3) != 3) && !scrollin;

      if (scrollin)
      {
        // bit decoder or some bullshit i don't know what i'm doing please h
        int scrollDir = btn & 3;
        bool blur = (btn & 16) != 0;
        if (!blur)
        {

          if (scrollDir == 0)
            event.scrollY--;
          else if (scrollDir == 1)
            event.scrollY++;
        }
        else
        {
          if (scrollDir == 0)
            event.scrollX--;
          else if (scrollDir == 1)
            event.scrollX++;
        }
      }

      else
      {
        if (action == 'M' && ((btn & 3) != 3))
          event.pressed = true;
        else if (action == 'm' || ((btn & 3) == 3))
          event.released = true;
      }
    }
    return event;
  }
  if (ipt[0] != '[')
    return event;

  switch (ipt[1])
  {
  case 'A':
    event.key = 'w';
    break;
  case 'B':
    event.key = 's';
    break;
  case 'D':
    event.key = 'a';
    break;
  case 'C':
    event.key = 'd';
    break;
  }
  return event;
}