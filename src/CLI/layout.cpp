#include "layout.h"

void centerAlign(std::string &str, int &w)
{
  int len = 0;
  bool esc = false;
  for (char c : str) // center it
  {
    if (c == '\033')
      esc = true; // its an escape character, which we dont count
    else if (esc && c == 'm')
      esc = false;
    else if (!esc)
      len++;
  }
  if (len < w)
  {
    int pad = w - len;
    int lPad = pad / 2;
    int rPad = pad - lPad;
    str.insert(0, lPad, ' ');
    str.append(rPad, ' ');
  }
}