#pragma once

class CLI
{
public:
  void run(int argc, char *argv[]);

private:
  void help();
  void info();
  void editRamp();
  void init(int argc, char *argv[]);
};