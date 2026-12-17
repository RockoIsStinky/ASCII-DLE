// the main code that runs everythang
// pencil = 0, eraser = 255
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

  int wPx = 150;
  int hPx = 50;
  Canvas canvas(wPx, hPx, 255);
  // components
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
  // incase i have dihmentia
  Tool pencil(5, 0, true), eraser(5, 255, false); // the last property is the value change property

  Toolbar toolbar({pencil, eraser});
  toolbar.setTool(0);
  Tool initialTool = toolbar.getTool();
  int toolVal = initialTool.getVal();
  canChange = initialTool.canChange();

  // init cursor pos
  cX = 0.0, cY = 0.0;

  while (running)
  {
    IptEvent event;
    while (true)
    {
      event = input.getIpt();
      if (event.key == 0 && !event.isMouse)
        break;
      canvasChanged = true;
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
        if (spaceHeld)
        {
          if (canChange)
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
      if (drawing)
        toolbar.getTool().draw(canvas, cX, cY, toolSize, toolVal, toolBlur);
    }
    if (canvasChanged)
    {
      Canvas preview = canvas;

      if (!drawing)
        toolbar.getTool().draw(preview, cX, cY, toolSize, toolVal, toolBlur);
      renderer.render(preview);
      std::cout << "\033[2K\r"
                << "X: " << cX
                << " Y: " << cY
                << " | size: " << toolSize
                << " | blur: " << toolBlur
                << " | val: " << toolVal
                << " | canChange: " << canChange
                << " | space: "
                << (std::chrono::duration_cast<std::chrono::milliseconds>(
                        Clock::now() - lastSpaceTime)
                        .count() < 600)
                << std::flush;
      canvasChanged = false; // optimization
    }
  }
}