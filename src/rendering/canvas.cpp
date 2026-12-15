#include "canvas.h"

#include <algorithm>

Canvas::Canvas(int sizeX, int sizeY, uint8_t initVal) : w(sizeX), h(sizeY)
{
  pixels.resize(h, std::vector<uint8_t>(w, initVal));
}

int Canvas::getSizeX() const
{
  return w;
}
int Canvas::getSizeY() const
{
  return h;
}

uint8_t Canvas::getPx(int x, int y) const
{
  return pixels[y][x];
}

void Canvas::setPx(int x, int y, uint8_t val)
{
  pixels[y][x] = val;
}

void Canvas::clear(uint8_t val)
{
  for (int y = 0; y < h; y++)
  {
    for (int x = 0; x < w; x++)
    {
      pixels[y][x] = val;
    }
  }
}

bool Canvas::inCanvas(int x, int y) const
{
  return (x >= 0 && y >= 0 && x < w && y < h);
}