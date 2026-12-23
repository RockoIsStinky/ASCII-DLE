#include "init.h"
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#include <filesystem>
#endif

int columns = 0, rows = 0;

Config Initializer::parse(int argc, char *argv[])
{

  if (argc != 2 && argc != 5 && argc != 8)
  { // cuz we passed argc - 1
    std::cerr << "invalid arugment, Try 'asii-dle help'.\n";
    std::exit(1);
  }
  Config config;
  try
  { // only 3 possible cases
    if (argc >= 2)
    {
      std::string_view lastArg(argv[argc - 1]);
      if (lastArg.size() > 4 && lastArg.substr(lastArg.size() - 4) == ".txt")
        config.outputPath = argv[argc - 1]; // write file

      getSize();
      std::string_view w_arg(argv[0]);
      std::string_view h_arg(argv[1]);

      config.w = (w_arg == "max") ? columns : std::stoi(std::string(w_arg));
      config.h = (h_arg == "max") ? rows : std::stoi(std::string(h_arg));

      if (config.w > columns || config.h > rows)
      {
        std::cerr << "canvas size too big, current max capacity: " << columns << ", " << rows << '\n';
        std::exit(1);
      }
    }
    if (argc >= 5)
    {
      config.bR = std::stoi(argv[2]);
      config.bG = std::stoi(argv[3]);
      config.bB = std::stoi(argv[4]);
    }
    if (argc >= 8)
    {
      config.tR = std::stoi(argv[5]);
      config.tG = std::stoi(argv[6]);
      config.tB = std::stoi(argv[7]);
    }
  }
  catch (const std::exception &)
  {
    std::cerr << "invalid arugment, Try 'asii-dle help'.\n";
    std::exit(1);
  }
  return config;
}

void Initializer::getSize()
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
}