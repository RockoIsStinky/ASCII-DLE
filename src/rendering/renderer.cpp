// ily c++

#include "renderer.h"
#include "canvas.h"

#include <string>
#include <iostream>

void Renderer::render(const Canvas &canvas) const
{
  const std::string ramp = "@B8#B%*oahkbdpqwmZO0QLCJUYXzcvunxrjft/\\|()1{}[]?-_+~<>i!lI;:,\"^`'. "; // brightness ramp, ascii shit
  std::string frame;                                                                                // the ascii canvas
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
  std::cout << "\033[H" << frame << std::flush;
}
