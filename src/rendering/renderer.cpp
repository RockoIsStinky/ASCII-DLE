// ily c++

#include "renderer.h"
#include "canvas.h"

#include <string>
#include <iostream>

// clank

void Renderer::setRamp(const std::string newRamp)
{ // supports UTF-8 ramps
  ramp.clear();
  for (size_t i = 0; i < newRamp.size();)
  {
    unsigned char c = static_cast<unsigned char>(newRamp[i]);
    size_t charLen = 1;
    if ((c & 0xE0) == 0xC0)
      charLen = 2;
    else if ((c & 0xF0) == 0xE0)
      charLen = 3;
    else if ((c & 0xF8) == 0xF0)
      charLen = 4;

    ramp.push_back(newRamp.substr(i, charLen));
    i += charLen;
  }
}
void Renderer::render(const Canvas &canvas) const
{
  // brightness ramp, left is the brightest and right is the darkest
  // there is alot of variation in letters and they kinda share the same brightness level? like () or B8, and that is js because I want more detail
  // and the smaller the ramp is, the less detailed and plain it will be
  std::string frame; // the ascii canvas
  // this will convert everything to ascii character based on each pixel's value (brightness)
  for (int y = 0; y < canvas.getSizeY(); y++)
  {
    for (int x = 0; x < canvas.getSizeX(); x++)
    {
      uint8_t val = canvas.getPx(x, y);
      int idx = val * (ramp.size() - 1) / 255;

      frame += ramp[idx]; // shading
    }
    frame += '\n';
  }
  std::cout << frame << std::flush;
}

std::string Renderer::getFrame(const Canvas &canvas) const
{ // its just the code above but returned the frame
  std::string frame;
  for (int y = 0; y < canvas.getSizeY(); y++)
  {
    for (int x = 0; x < canvas.getSizeX(); x++)
    {
      uint8_t val = canvas.getPx(x, y);
      int idx = val * (ramp.size() - 1) / 255;

      frame += ramp[idx]; // shading
    }
    frame += '\n';
  }
  return frame;
}