// the main code that runs everythang
#include "editor.h"
#include "input.h"
#include "renderer.h"
#include "canvas.h"

#include <stdio.h>
#include <iostream>

void Editor::run()
{

  Canvas canvas(60, 25, 255);
  Renderer renderer;
  double cx = canvas.getSizeX() / 3.0;
  double cy = canvas.getSizeY() / 3.0;

  double radius = 15.0;
  double thickness = 7.0;

  for (int y = 0; y < canvas.getSizeY(); y++)
  {
    for (int x = 0; x < canvas.getSizeX(); x++)
    {
      double dx = x - cx;
      double dy = (y - cy) * 2.0;

      double distance = std::sqrt(dx * dx + dy * dy);

      double offset = std::abs(distance - radius);

      if (offset <= thickness)
      {
        double t = offset / thickness;

        // Smooth grayscale transition
        t = t * t * (3.0 - 2.0 * t);

        int brightness = 20 + t * 235;

        canvas.setPx(x, y, brightness);
      }
    }
  }
  Input input;
  running = true;
  std::cout << "\033[2J\033[H";
  renderer.render(canvas);
  while (running)
  {
    char key = input.getIpt();
    // basicinputs
    switch (key)
    {
    case 'w':
      cY++;
      break;
    case 's':
      cY--;
      break;
    case 'a':
      cX--;
      break;
    case 'd':
      cX++;
      break;

    case 'q':
      running = false;
      break;
    }

    std::cout << "\033[2K\r"
              << "X: " << cX
              << " Y: " << cY
              << std::flush;
  }
}