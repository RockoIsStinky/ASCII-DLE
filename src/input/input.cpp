// most of the code is taken from stack overflow forums
// i'm unexperienced in this parsing stuff
#include "input.h"
#include <iostream>
#include <termios.h>

#include <unistd.h>

bool Input::nextChar(char &out)
{ // buffering to speed up input processing
  if (bufferPos >= bufferLen)
  { // if the buffer positin has passed through all the characters, it will refill the buffer with the raw buffer
    bufferLen = read(STDIN_FILENO, rawBuffer, sizeof(rawBuffer));
    bufferPos = 0; // reset the buffer position for another pass
    if (bufferLen <= 0)
      return false; // so if we reach EOF or an error then we will return false, no more available characters
  }
  // loop pass, adds the buffered character to the reference var and then return
  out = rawBuffer[bufferPos++];
  return true;
}

void Input::initInput()
{
  // read terminal attributes into the setting var
  if (tcgetattr(STDIN_FILENO, &settings) == -1)
    return;
  raw = settings;
  // input flags
  raw.c_iflag &= ~(ICRNL | IXON | BRKINT | INPCK | ISTRIP);
  raw.c_lflag &= ~(ICANON | ECHO | ISIG | IEXTEN);

  // no input block
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 0;

  if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == -1)
    return;
  init = true;
  std::cout << "\033[?1003h" // tracks all mouse movement
            << "\033[?1006h" // SGR extended mode, required for mouse coords > 233 & parsing
            << std::flush;   // bullshit i dont know what im doing
}

void Input::disableRaw()
{
  // disable buffer too
  bufferPos = 0;
  bufferLen = 0;
  tcsetattr(STDIN_FILENO, TCSANOW, &settings);
  std::cout << "\033[?1006l\033[?1003l\033[?1002l\033[?1000l" << std::flush;
  if (init)
    tcsetattr(STDIN_FILENO, TCSANOW, &settings);
  tcflush(STDIN_FILENO, TCIFLUSH); // leftover mouse coords
}

void Input::enableRaw()
{
  if (!init)
    return;

  tcsetattr(STDIN_FILENO, TCSANOW, &raw);
  std::cout << "\033[?1003h\033[?1006h" << std::flush; // enable mosue tracking n sgr
}

Input::~Input()
{                            // destructor
  std::cout << "\033[?1006l" // disables sgr
            << "\033[?1003l" // disbles moues tracking overall
            << "\033[?1002l" // disables button motion tracking, reporting mouse movement while holding
            << "\033[?1000l" // disables mouse clicks

            << std::flush;
  if (init)
    tcsetattr(STDIN_FILENO, TCSANOW, &settings);
}
IptEvent Input::getIpt()
{                       // input parser
  IptEvent event = {0}; // rst
  char key;
  if (!nextChar(key))
    return event;
  if (key != '\033') // escape key is \033, so if the key isnt esc, then we return it
  {
    event.key = key;
    return event;
  }
  // parses sgr
  char ipt[2];
  if (!nextChar(ipt[0]) || !nextChar(ipt[1]))
    return event;

  if (ipt[1] == '<')
  {
    char buffer[32];
    int i = 0;
    while (i < 31 && nextChar(buffer[i]))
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

      else if ((btn & 32) == 0)
      {
        if (action == 'M' && ((btn & 3) != 3))
          event.pressed = true;
        else if (action == 'm')
          event.released = true;
      }
    }
    return event;
  }
  if (ipt[0] != '[')
    return event;

  switch (ipt[1])
  { // arrows to wasd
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