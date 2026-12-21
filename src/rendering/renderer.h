#pragma once
#include "canvas.h"
#include <string>

class Canvas;
class Renderer
{
public:
  void render(const Canvas &canvas) const; // nothing much, just the constructor
  std::string getFrame(const Canvas &canvas) const;
};