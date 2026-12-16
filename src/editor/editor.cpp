// the main code that runs everythang
#include "editor.h"
#include "input.h"
#include "renderer.h"
#include "canvas.h"
#include "../tools/tool.h"
#include "../toolbar/toolbar.h"

#include <stdio.h>
#include <cstdio>
#include <iostream>

void Editor::run()
{

  Canvas canvas(150, 50, 255);
  Renderer renderer;
  Input input;
  toolSize = 3;
  running = true;
  drawing = false;
  std::cout << "\033[2J\033[H";
  renderer.render(canvas);

  Tool pencil(5, 0); // black ink
  Tool eraser(5, 255);

  Toolbar toolbar({pencil, eraser});
  toolbar.setTool(0);
  cX = canvas.getSizeX() / 2.0;
  cY = canvas.getSizeY() / 2.0;

  while (running)
  {
    IptEvent event = input.getIpt();
    char key = event.key;
    // basicinputs
    if (event.isMouse)
    { // js flashbacks nonono
      cX = event.x - 1;
      cY = event.y - 1;
      if (event.pressed)
      {
        drawing = true;
      }
      if (event.released)
      {
        drawing = false;
      }
      toolSize += event.scrollX;
      if (toolSize < 1)
        toolSize = 1;
    }
    else
    {
      switch (key)
      {
      case 'w':
        cY--;
        break;
      case 's':
        cY++;
        break;
      case 'a':
        cX--;
        break;
      case 'd':
        cX++;
        break;
      case '0' ... '9':
      {
        int idx = key - '1'; // convert to int
        if (toolbar.hasTool(idx))
          toolbar.setTool(idx);
        break;
      }

      case 'q':
        running = false;
        break;
      }
    }
    Canvas preview = canvas;
    int toolVal = toolbar.getTool().getVal();
    if (drawing)
    {
      toolbar.getTool().draw(canvas, cX, cY, toolSize, toolVal);
      preview = canvas;
    }
    else
    {
      toolbar.getTool().draw(preview, cX, cY, toolSize, toolVal);
    }
    renderer.render(preview);

    std::cout << "\033[2K\r"
              << "X: " << cX
              << " Y: " << cY
              << std::flush;
  }
}