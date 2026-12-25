#include "canvas.h"

#include <algorithm>
#include <string>

Canvas::Canvas(int sizeX, int sizeY, uint8_t initVal) : w(sizeX), h(sizeY)
{ // resize the canvas matrix to w & h
  pixels.resize(h, std::vector<uint8_t>(w, initVal));
}

// getters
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

// setters

void Canvas::setCanvas(Canvas &canvas)
{
  pixels = canvas.pixels;
}

void Canvas::setPx(int x, int y, uint8_t val)
{
  pixels[y][x] = val;
}

void Canvas::setArea(int x1, int y1, int x2, int y2, uint8_t val)
{
  // depends on the direction of the growth
  // the start and ending points may be different so we change it because of the constant increasing loop (y++ and x++)
  int startX = (x1 > x2) ? x2 : x1;
  int endX = (x2 > x1) ? x2 : x1;
  int startY = (y1 > y2) ? y2 : y1;
  int endY = (y2 > y1) ? y2 : y1;
  for (int y = startY; y < endY; y++)
  {
    for (int x = startX; x < endX; x++)
    {
      pixels[y][x] = val; // we can also call getPx but i find that abit weird
    }
  }
}

void Canvas::clear(uint8_t val)
{
  // clear the entire canvas
  for (int y = 0; y < h; y++)
  {
    for (int x = 0; x < w; x++)
    {
      pixels[y][x] = val;
    }
  }
}

bool Canvas::inCanvas(int x, int y) const
{ // check if a set of coords is inside the canvas size
  return (x >= 0 && y >= 0 && x < w && y < h);
}