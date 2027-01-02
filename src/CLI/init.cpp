#include "init.h"
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

int columns = 0, rows = 0;

void Initializer::parseCol(std::string ipt, int (&col)[3])
{ // mega helpfull function
  if (ipt.size() < 5 || ipt.back() != ')' || (ipt.substr(0, 4) != "hsv(" && ipt.substr(0, 4) != "rgb("))
  {
    std::cerr << "invalid format. expected hsv(h, s, v) or rgb(r, g, b) with quotations around them\n";
    std::exit(1);
  }
  std::string vals = ipt.substr(4, ipt.size() - 5);
  size_t comma1 = vals.find(',');             // red the first comma
  size_t comma2 = vals.find(',', comma1 + 1); // start from the 2nd comma since we dont want to receive it again
  if (comma1 == std::string::npos ||
      comma2 == std::string::npos ||
      comma1 == 0 ||
      comma2 == comma1 + 1 ||
      comma2 == vals.size() - 1)
  {
    std::cerr << "invalid format. expected hsv(h, s, v) or rgb(r, g, b)\n";
    std::exit(1);
  }

  float val1 = std::stof(vals.substr(0, comma1));
  float val2 = std::stof(vals.substr(comma1 + 1, comma2 - comma1 - 1));
  float val3 = std::stof(vals.substr(comma2 + 1));

  if (ipt.substr(0, 4) == "hsv(" && ipt.back() == ')')
  {

    float s = val2 / 100.0f;
    float v = val3 / 100.0f;

    val1 = std::clamp(val1, 0.0f, 359.999f);

    s = std::clamp(s, 0.0f, 1.0f);
    v = std::clamp(v, 0.0f, 1.0f);

    float c = v * s;
    float x = c * (1.0f - std::abs(std::fmod(val1 / 60.0f, 2.0f) - 1.0f));
    float m = v - c;

    float r1, g1, b1;

    if (val1 < 60)
      r1 = c, g1 = x, b1 = 0;
    else if (val1 < 120)
      r1 = x, g1 = c, b1 = 0;
    else if (val1 < 180)
      r1 = 0, g1 = c, b1 = x;
    else if (val1 < 240)
      r1 = 0, g1 = x, b1 = c;
    else if (val1 < 300)
      r1 = x, g1 = 0, b1 = c;
    else
      r1 = c, g1 = 0, b1 = x;

    col[0] = static_cast<int>((r1 + m) * 255);
    col[1] = static_cast<int>((g1 + m) * 255);
    col[2] = static_cast<int>((b1 + m) * 255);
  }
  if (ipt.substr(0, 4) == "rgb(" && ipt.back() == ')')
  { // clamping it
    col[0] = std::clamp(static_cast<int>(val1), 0, 255);
    col[1] = std::clamp(static_cast<int>(val2), 0, 255);
    col[2] = std::clamp(static_cast<int>(val3), 0, 255);
  }
}

Config Initializer::parse(int argc, char *argv[])
{

  if (argc < 2 || argc > 5)
  {
    std::cerr << "invalid argument. try 'ascii-dle help'.\n";
    std::exit(1);
  }
  Config config;
  try
  { // only 3 possible cases
    if (argc >= 2)
    {
      std::string_view lastArg(argv[argc - 1]);

      if (argc >= 3 && lastArg.size() >= 4 && lastArg.substr(lastArg.size() - 4) == ".txt")
      {
        config.outputPath = argv[argc - 1];
        argc--;
      }

      getSize();
      std::string_view w_arg(argv[0]);
      std::string_view h_arg(argv[1]);

      config.w = (w_arg == "max") ? columns : std::stoi(std::string(w_arg));
      config.h = (h_arg == "max") ? rows : std::stoi(std::string(h_arg));

      if (config.w <= 0 || config.h <= 0 ||
          config.w > columns || config.h > rows)
      {
        std::cerr << "canvas size not valid, current max capacity: " << columns << ", " << rows << '\n';
        std::exit(1);
      }
    }
    if (argc >= 3)
    { // ascii-dle new max max "hsv(10, 10, 10)" "rgb(10, 10, 10)", yes they gotta be quoted or zsh will throw an error
      parseCol(argv[2], config.bCol);
    }
    if (argc >= 4)
    {
      parseCol(argv[3], config.tCol);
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