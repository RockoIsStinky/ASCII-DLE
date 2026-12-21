#include "cli.h"
#include "init.h"
#include "editor.h"
#include <iostream>
#include <string>

void CLI::run(int argc, char *argv[])
{
  if (argc == 1)
  {
    Config config;
    Editor editor;
    editor.run(config);
    return;
  }
  std::string command = argv[1];

  if (command == "help")
    help();
  else if (command == "ver")
    version();
  else if (command == "canvas")
  {
    Initializer initializer;
    Config config = initializer.parse(argc - 2, argv + 2);
    Editor editor;
    editor.run(config);
  }
  else{
    Initializer initializer;
    Config config = initializer.parse(argc - 1, argv + 1);
    Editor editor;
    editor.run(config);
  }
}
void CLI::help()
{
  std::cout << "\nASCII-DLE - SHIITTY ASCII DOODLER: \n"
  << "\nUSAGE:\n"
  << "  asciidle [rows] [columns] [bgR] [bgG] [bgB] [textR] [textG] [textB] \n"
  << "\nARGS (all optional):\n"
  << "  [rows]                Canvas width in characters (default: 150) \n"
  << "  [columns]             Canvas height in characters (default: 50) \n"
  << "  [bgR, bgG, bgB]       Background's RGB, HSV support coming soon^TM \n"
  << "  [textR, textG, textB] Text's RGB, HSV Support Coming soon^TM \n"
  << "\nOPTIONS: \n"
  << "  help:                 Show this help message \n"
  << "  ver:                  Show current version\n"
  << "\nEXAMPLES: \n"
  << "ascii-dle 150 50 20 90 255 255 255 255   150x50 Retro Blue Background & White Text Canvas\n"
  << "ascii-dle 150 50 0 0 0 255 255 255      150x50 Pure Black N White\n\n";
}
void CLI::version()
{
  std::cout << "ASCII-DLE Alpha v0.0.53";
}