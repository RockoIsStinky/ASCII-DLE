#include "input.h"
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
}

Input::~Input()
{
  if (init)
    tcsetattr(STDIN_FILENO, TCSANOW, &settings);
}
char Input::getIpt()
{
  char key;

  if (read(STDIN_FILENO, &key, 1) != 1)
    return '\0';
  if (key != '\033')
    return key; // escape key

  char ipt[2];
  if (read(STDIN_FILENO, &ipt[0], 1) != 1 || read(STDIN_FILENO, &ipt[1], 1) != 1)
    return '\0';
  if (ipt[0] != '[')
    return '\0';
  switch (ipt[1])
  { // scrmbl flashback
    // if the order isn't WASD, ur js wierd
  case 'A':
    return 'w'; // u
  case 'B':
    return 's'; // d
  case 'D':
    return 'a'; // r
  case 'C':
    return 'd'; // l
  default:
    return '\0';
  }

  return key;
}