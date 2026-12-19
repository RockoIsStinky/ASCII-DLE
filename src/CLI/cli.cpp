#include "cli.h"
#include "init.h"
#include "editor.h"
#include <iostream>
#include <string>

void CLI::run(int argc, char *argv[])
{
  if (argc == 1)
  {
    std::cout << "better init coming soon, for now fill out all the parameters ples :D";
    return;
  }
  std::string command = argv[1];

  if (command == "help")
    help();
  else if (command == "version")
    version();
  else if (command == "init")
  {
    Initializer initializer;
    Config config = initializer.parse(argc - 2, argv + 2);
    Editor editor;
    editor.run(config);
  }
  else
    std::cout << "unknown command: " << command << "\ntry ascii-dle help. \n";
}
void CLI::help()
{
  std::cout << "ASCII-DLE command help";
}
void CLI::version()
{
  std::cout << "ASCII-DLE Alpha v0.0.5";
}