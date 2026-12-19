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

#include <string>
#include <sys/ioctl.h>
#include <unistd.h>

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

void Editor::setText(int r, int g, int b)
{
  std::cout << "\033[38;2;" << r << ";" << g << ";" << b << "m";
}

void Editor::setBackground(int r, int g, int b)
{ // rgb oh nonono
  winsize size{};
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &size);

  std::cout << "\033[48;2;" << r << ";" << g << ";" << b << "m";
  std::cout << "\033[2J\033[H";

  for (int y = 0; y < size.ws_row; y++)
  {
    std::cout << std::string(size.ws_col - 1, ' ');
    std::cout << "\033[E";
  }

  std::cout << "\033[H" << std::flush;
}

void Editor::run(const Config &config)
{
  // 150 x 50 default
  Canvas canvas(config.w, config.h, 255);

  // components
  Renderer renderer;
  Input input;

  // init background color
  setBackground(config.bR, config.bG, config.bB);
  setText(config.tR, config.tG, config.tB);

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
          if (currTool == &rectangle)
          {
            // draw when release
            updateToolInput(toolInput, sX, sY, cX, cY, toolVal, toolSize, toolBlur);
            currTool->run(canvas, toolInput);
          }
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
          std::cout << "\033[0m" << std::flush;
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