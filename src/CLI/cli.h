#pragma once

class CLI
{
public:
  void run(int argc, char *argv[]);

private:
  void help();
  void version();
  void init(int argc, char *argv[]);
};