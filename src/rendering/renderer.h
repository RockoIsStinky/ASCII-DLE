#pragma once
#include "canvas.h"
#include <string>

class Renderer
{
private:
  std::vector<std::string> ramp;

public:
  void setRamp(const std::string newRamp);
  void render(const Canvas &canvas) const; // nothing much, just the constructor
  std::string getFrame(const Canvas &canvas) const;
};