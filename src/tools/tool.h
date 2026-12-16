#pragma once

#include <cstdint>
#include "canvas.h"

class Tool
{
public:
  Tool(int rad, int val = 0);
  int getRad() const;
  uint8_t getVal() const;
  void draw(Canvas &canvas, int x, int y, int rad, int val);

private:
  int rad;
  uint8_t val;
};