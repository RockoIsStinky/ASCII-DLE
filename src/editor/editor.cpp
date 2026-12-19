// the main code that runs everythang
// pencil = 0, eraser = 255
#include "editor.h"
#include "input.h"
#include "renderer.h"
#include "canvas.h"

// tool handlers
#include "toolInput.h"
#include "paintTool.h"
#include "rectTool.h"

// toolbar
#include "toolbar.h"

#include <stdio.h>
#include <cstdio>
#include <iostream>
#include <chrono>

void Editor::updateToolInput(ToolInput &input, int sX, int sY, int cX, int cY, int val, int rad, float blur)
{
  input.sX = sX;
  input.sY = sY;
  input.cX = cX;
  input.cY = cY;
  input.val = val;
  input.rad = rad;
  input.blur = blur;
}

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

  ToolInput toolInput;
  PaintTool pencil(0, true), eraser(255, false); // the last property is the value change property
  RectTool rectangle(0, true);

  Toolbar toolbar({&pencil, &eraser, &rectangle});
  toolbar.setTool(0);
  Tool *initialTool = toolbar.getTool();
  int toolVal = initialTool->getVal();
  canChange = initialTool->canChange();

  // init cursor pos
  cX = 0.0, cY = 0.0;

  while (running)
  {
    currTool = toolbar.getTool();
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
          sX = cX;
          sY = cY;
        }
        if (event.released)
        {
          drawing = false;
        }
        if (drawing && currTool != &rectangle)
        {
          updateToolInput(toolInput, sX, sY, cX, cY, toolVal, toolSize, toolBlur);
          currTool->run(canvas, toolInput);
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
            currTool = toolbar.getTool();
            toolVal = currTool->getVal();
            canChange = currTool->canChange();
          }
          break;
        }

        case 'q':
          running = false;
          break;
        }
      }
      updateToolInput(toolInput, sX, sY, cX, cY, toolVal, toolSize, toolBlur);
    }
    if (canvasChanged)
    {
      Canvas preview = canvas;
      if (currTool == &rectangle)
      {

        updateToolInput(toolInput, (drawing) ? sX : (cX + 1), (drawing) ? sY : (cY + 1), cX, cY, toolVal, toolSize, toolBlur);
        currTool->run(preview, toolInput);
      }
      else
      {
        updateToolInput(toolInput, cX, cY, cX, cY, toolVal, toolSize, toolBlur);
        currTool->run(preview, toolInput);
      }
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