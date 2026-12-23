#include "init.h"
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

int columns = 0, rows = 0;

Config Initializer::parse(int argc, char *argv[])
{

  if (argc != 3 && argc != 6 && argc != 9)
  { // cuz we passed argc - 1
    std::cerr << "invalid arugment, Try 'asii-dle help'.\n";
    std::exit(1);
  }
  Config config;
  try
  { // only 3 possible cases
    if (argc >= 3)
    {
      if (std::string_view(argv[0]) == "max" || std::string_view(argv[1]) == "max")
        (std::string_view(argv[0]) == "max") ? config.w = columns : config.h = rows;
      else
      {
        config.w = std::stoi(argv[0]);
        config.h = std::stoi(argv[1]);
      }
      if (!inTerminal(config.w, config.h))
      {
        std::cerr << "canvas size too big, current max capacity: " << columns << ", " << rows << '\n';
        std::exit(1);
      }
    }
    if (argc >= 6)
    {
      config.bR = std::stoi(argv[2]);
      config.bG = std::stoi(argv[3]);
      config.bB = std::stoi(argv[4]);
    }
    if (argc >= 9)
    {
      config.tR = std::stoi(argv[5]);
      config.tG = std::stoi(argv[6]);
      config.tB = std::stoi(argv[7]);
    }
    config.outputPath = argv[argc - 1];
  }
  catch (const std::exception &)
  {
    std::cerr << "invalid arugment, Try 'asii-dle help'.\n";
    std::exit(1);
  }
  return config;
}

bool Initializer::inTerminal(int w, int h)
{
#ifdef _WIN32
  CONSOLE_SCREEN_BUFFER_INFO info;
  if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info))
  {
    columns = info.srWindow.Right - info.srWindow.Left + 1;
    rows = info.srWindow.Bottom - info.srWindow.Top + 1;
  }
#else
  struct winsize ws; // struct from unix terminal api

  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0)
  {
    columns = ws.ws_col - 5;
    rows = ws.ws_row - 5;
  }
#endif
  return w <= columns && h <= rows;
}