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
#include <chrono>

void Editor::run()
{

  Canvas canvas(150, 50, 255);
  Renderer renderer;
  Input input;
  toolSize = 3;
  toolBlur = 0.0f;
  running = true;
  drawing = false;

  using Clock = std::chrono::steady_clock;
  auto lastSpaceTime = Clock::now() - std::chrono::seconds(10);

  std::cout
      << "\033[2J\033[H";
  renderer.render(canvas);

  Tool pencil(5, 0); // black ink
  Tool eraser(5, 255);

  Toolbar toolbar({pencil, eraser});
  toolbar.setTool(0);
  Tool initialTool = toolbar.getTool();
  int toolVal = initialTool.getVal();
  canChange = initialTool.canChange();

  cX = canvas.getSizeX() / 2.0;
  cY = canvas.getSizeY() / 2.0;

  while (running)
  {
    IptEvent event = input.getIpt();
    char key = event.key;

    // mouse inputs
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

      auto msSinceSpace = std::chrono::duration_cast<std::chrono::milliseconds>(
                              Clock::now() - lastSpaceTime)
                              .count();
      bool spaceHeld = (msSinceSpace < 600);
      if (spaceHeld && canChange)
      {
        toolVal -= event.scrollY * 10;
        if (toolVal < 0)
          toolVal = 0;
        if (toolVal > 255)
          toolVal = 255;
      }
      else
      {
        toolSize += event.scrollY;
        if (toolSize < 1)
          toolSize = 1;
      }

      toolBlur += event.scrollX / 10.0f;
      if (toolBlur < 0.0f)
        toolBlur = 0.0;
      else if (toolBlur > 10.0f)
        toolBlur = 10.0;
    }
    else
    {
      switch (key)
      {
      case ' ':
        lastSpaceTime = Clock::now();
        break;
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

      case '1' ... '9':
      {
        int idx = key - '1'; // convert to int
        if (toolbar.hasTool(idx))
        {
          toolbar.setTool(idx);
          Tool tool = toolbar.getTool();

          if (!tool.canChange())
          {
            toolVal = tool.getVal();
            canChange = false;
          }
          else
            canChange = true;

          break;
        }
      }

      case 'q':
        running = false;
        break;
      }
    }
    Canvas preview = canvas;
    if (drawing)
    {
      toolbar.getTool().draw(canvas, cX, cY, toolSize, toolVal, toolBlur);
      preview = canvas;
    }
    else
    {
      toolbar.getTool().draw(preview, cX, cY, toolSize, toolVal, toolBlur);
    }
    renderer.render(preview);
    std::cout << "\033[2K\r"
              << "X: " << cX
              << " Y: " << cY
              << " | size: " << toolSize
              << " | blur: " << toolBlur
              << " | val: " << toolVal
              << std::flush;
  }
}