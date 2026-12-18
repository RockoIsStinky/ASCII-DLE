#pragma once
#include <cstdint>
#include <vector>

class Canvas
{
public:
  // val is the brightness, so we can determine the character on the ramp
  Canvas(int sizeX, int sizeY, uint8_t initVal);
  int getSizeX() const;
  int getSizeY() const;
  uint8_t getPx(int x, int y) const;
  void setPx(int x, int y, uint8_t val);
  void setArea(int x1, int y1, int x2, int y2, uint8_t val);

  void clear(uint8_t val = 255);
  bool inCanvas(int x, int y) const;

private:
  int w, h;
  std::vector<std::vector<uint8_t>> pixels; // 2d matrix liek a canvas
};