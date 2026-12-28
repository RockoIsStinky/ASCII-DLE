#include "init.h"
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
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
    columns = ws.ws_col;
    rows = ws.ws_row - 5;
  }
#endif
}

static std::filesystem::path getConfigPath()
{
#ifdef _WIN32
  const char *home = std::getenv("USERPROFILE");
#else
  const char *home = std::getenv("HOME");
#endif
  if (!home)
  {
    std::cerr << "error: home directory env var not found\n";
    return {};
  }
  return std::filesystem::path(home) / ".ascii-dle";
}

void saveRamp(const std::string &ramp)
{
  auto path = getConfigPath();
  if (path.empty())
    return;

  std::error_code ec;
  std::filesystem::create_directories(path, ec);
  if (ec)
  {
    std::cerr << "error creating directory: " << ec.message() << "\n";
    return;
  }

  std::ofstream file(path / "ramp.txt", std::ios::trunc);
  if (!file.is_open())
  {
    std::cerr << "error: could not open " << (path / "ramp.txt") << " for writing\n";
    return;
  }
  file << ramp;
}
std::string loadRamp(const std::string &fallback)
{
  auto path = getConfigPath();
  if (path.empty())
    return fallback;

  std::ifstream file(path / "ramp.txt");
  if (!file.is_open())
    return fallback;

  std::string ramp;
  std::getline(file, ramp);

  return ramp.empty() ? fallback : ramp;
}