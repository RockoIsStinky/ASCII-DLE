#include "layout.h"

int getWidth(const std::string &str)
{
  int len = 0;
  bool esc = false;
  for (unsigned char c : str)
  {
    if (c == '\033')
      esc = true;
    else if (esc && c == 'm')
      esc = false;
    else if (!esc && (c & 0xC0) != 0x80)
      len++;
  }
  return len;
}

void centerAlign(std::string &str, int w)
{
  std::stringstream ss(str);
  std::string line, res;
  while (std::getline(ss, line, '\n'))
  {
    int len = getWidth(line);
    if (len < w)
    {
      int pad = w - len;
      int lpad = pad / 2;
      int rPad = pad - lpad;
      line.insert(0, lpad, ' ');
      line.append(rPad, ' ');
    }
    res += line + "\n";
  }
  if (!str.empty() && str.back() != '\n' && !res.empty()) // if the string doesnt end w '\n'. remove the extra one added by the loop
    res.pop_back();

  str = res;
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

std::string highlight(const std::string &str)
{
  return "\033[7m" + str + "\033[27m"; // inverse
}