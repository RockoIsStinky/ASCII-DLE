#include "cli.h"
#include "init.h"
#include "editor.h"
#include <iostream>
#include <string>

void CLI::run(int argc, char *argv[])
{

  if (argc >= 2)
  {
    std::string command = argv[1];
    if (command == "help")
    {
      help();
      return;
    }
    else if (command == "ver")
    {
      version();
      return;
    }
    else if (command == "canvas")
    {
      Initializer initializer;
      Config config = initializer.parse(argc - 2, argv + 2);
      Editor editor;
      editor.run(config);
      return;
    }
  }
  Initializer initializer;
  Config config = initializer.parse(argc - 1, argv + 1);
  Editor editor;
  editor.run(config);
}
void CLI::help()
{
  std::cout << "\nASCII-DLE - SHIITTY ASCII DOODLER: \n"
            << "\n \033[7m USAGE \033[0m\n"
            << "  asciidle canvas [rows] [columns] | [bgR] [bgG] [bgB] [textR] [textG] [textB] | [path/to/savefile.txt] \n"
            << "\n \033[7m ARGS - OPTIONAL  \033[0m\n"
            << "  [rows]                 Canvas width in characters (default: 150) \n"
            << "  [columns]              Canvas height in characters (default: 50) \n"
            << "  [bgR, bgG, bgB]        Background's RGB, HSV support coming soon^TM \n"
            << "  [textR, textG, textB]  Text's RGB, HSV Support Coming soon^TM \n"
            << "  [path/to/savefile.txt] The path to where your ascii file will be saved \n"
            << "\n \033[7m CONTROLS \033[0m \n"
            << "  Key 1: Pencil, Key 2: Eraser, Key 3: Rectangle \n"
            << "  Scroll: Tool Size, Space + Scroll: Tool's Brightness / Value, ^ + Scroll: Tool's Softness \n"
            << "\n \033[7m OPTIONS \033[0m \n"
            << "  help:                 Show this help message \n"
            << "  ver:                  Show current version\n"
            << "\n \033[7m EXAMPLES \033[0m \n"
            << "  ascii-dle canvas 150 50 20 90 255 255 255 255 retro.txt  150x50 Retro Blue Background & White Text Canvas\n"
            << "  ascii-dle canvas 300 10                                  300x10 Wide Canvas with default terminal colors\n"
            << "  ascii-dle canvas 50 50                                   50x50 Small Canvas with default terminal colors\n"
            << "  ascii-dle canvas max max bigcanvas.txt                   Max terminal size with default terminal colors\n"
            << "  ascii-dle canvas 150 50 0 0 0 255 255 255 noir.txt       150x50 Pure Black N White\n"
            << "  ascii-dle canvas 150 50 255 255 255                      150x50 White background \n\n";
}
void CLI::version()
{
  std::cout << "ASCII-DLE Alpha v0.0.58";
}