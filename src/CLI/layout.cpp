#include "layout.h"

void centerAlign(std::string &str, int w)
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

void wrap(std::string &str, int w)
{
  bool ansi = false;
  int col = 0;
  for (size_t i = 0; i < str.size(); ++i)
  {
    if (str[i] == '\x1b')
      ansi = true;
    if (ansi)
    {
      if (str[i] == 'm')
        ansi = false;
      continue;
    }
    if (col >= w)
    {
      while (i < str.size() && str[i] == ' ')
        str.erase(i, 1);
      str.insert(i, "\n");
      col = 0;
      continue;
    }
    col++;
  }
}

std::string highlight(std::string str)
{
  return "\033[30;107m" + str + "\033[0m";
}