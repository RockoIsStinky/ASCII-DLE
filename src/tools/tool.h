#pragma once

#include <cstdint>
#include "canvas.h"

class Tool
{
public:
  Tool(int rad, int val = 0, bool valChange = true);
  int getRad() const;
  bool canChange() const;
  uint8_t getVal() const;
  void draw(Canvas &canvas, int x, int y, int rad, int val, float blur);

private:
  int rad;
  bool valChange = false;
  uint8_t val;
};