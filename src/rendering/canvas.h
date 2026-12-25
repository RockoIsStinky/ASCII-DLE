#pragma once
#include <cstdint>
#include <vector>
#include <string>

class Canvas
{
public:
  // constructor
  Canvas(int sizeX, int sizeY, uint8_t initVal);

  // GETTERS
  int getSizeX() const;
  int getSizeY() const;
  uint8_t getPx(int x, int y) const;
  bool inCanvas(int x, int y) const;

  // SETTERS
  void setPx(int x, int y, uint8_t val);
  void setArea(int x1, int y1, int x2, int y2, uint8_t val);
  void clear(uint8_t val = 255);
  void setCanvas(Canvas &canvas);

private:
  int w, h;
  std::vector<std::vector<uint8_t>> pixels; // 2d matrix like a canvas
};