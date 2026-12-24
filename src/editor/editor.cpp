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

// needed libs
#include <stdio.h>
#include <cstdio>
#include <iostream>
#include <fstream>
#include <chrono>

#include <string>
#include <sys/ioctl.h>
#include <unistd.h>

void Editor::updateToolInput(ToolInput &input, int sX, int sY, int cX, int cY, int val, int rad, float blur)
{ // this is just a helper function so i dont have to do this everytime i wanna update
  input.sX = sX;
  input.sY = sY;
  input.cX = cX;
  input.cY = cY;
  input.val = val;
  input.rad = rad;
  input.blur = blur;
}

// rgb gives me direct conversion, although i would prefer hsv
void Editor::setText(int r, int g, int b)
{ // color setters go brrr
  std::cout << "\033[38;2;" << r << ";" << g << ";" << b << "m";
}

void Editor::setBackground(int r, int g, int b)
{
  char buf[32];
  snprintf(buf, sizeof(buf), "\033]11;rgb:%02x/%02x/%02x\007", r, g, b);
  std::cout << buf << "\033[2J\033[H" << std::flush;
}

void Editor::saveDrawing(const Renderer &renderer, const Canvas &canvas, Config &config)
{
  std::string saveStr = renderer.getFrame(canvas);
  std::ofstream outFile(config.outputPath);
  if (!outFile.is_open())
  {
    std::cerr << "error: could not create file :(\n";
  }
  outFile << saveStr;
  outFile.close();
}
void Editor::promptSave(const Renderer &renderer, const Canvas &canvas, Config &config, Input &input)
{
  paused = true;
  std::string path;
  size_t cursor = 0; // cursor pos for arrow nav

  auto redraw = [&]()
  {
    std::cout << "\r\033[2K\033[?25h"
              << "\033[30;107m SAVE \033[0m Enter file path: " << path;
    size_t back = path.size() - cursor;
    if (back > 0)
      std::cout << "\033[" << back << "D"; // move terminal cursor
    std::cout << std::flush;
  };

  redraw();

  while (true)
  {
    IptEvent ev = input.getIpt();
    if (ev.isMouse || ev.key == 0)
      continue;
    if (ev.key == '\r' || ev.key == '\n') // entering creates a new lien so
      break;
    else if (ev.key == 27)
    { // esc
      IptEvent next = input.getIpt();
      if (next.key == '[')
      {
        IptEvent dir = input.getIpt();
        if (dir.key == 'D' && cursor > 0)
        {
          cursor--;
          redraw();
        } // left arrow
        else if (dir.key == 'C' && cursor < path.size())
        {
          cursor++;
          redraw();
        } // right arrow
        else
        {
          while (input.getIpt().key != 0)
          {
          }
        } // ignore other sequence
        continue;
      }
      path.clear(); // standalone esc
      break;
    }
    else if ((ev.key == 127 || ev.key == 8) && cursor > 0)
    {
      path.erase(cursor - 1, 1);
      cursor--;
      redraw();
    }
    else if (ev.key >= 32 && ev.key <= 126)
    {
      path.insert(cursor, 1, ev.key);
      cursor++;
      redraw();
    }
  }
  std::cout << "\033[?25l" << std::flush;
  paused = false;
  canvasChanged = true; // updates

  if (!path.empty())
  { // didy sus
    config.outputPath = path;
    saveDrawing(renderer, canvas, config);
  }
}

void Editor::run(Config &config)
{
  // 150 x 50 default
  Canvas canvas(config.w, config.h, 255);

  // components
  Renderer renderer;
  Input input;

  // init background color
  setBackground(config.bR, config.bG, config.bB);
  setText(config.tR, config.tG, config.tB);

  // set my variables so everything wont get messed up once loop starts
  toolSize = 3;
  toolBlur = 0.0f;
  running = true;
  drawing = false;

  // for holding detection
  using Clock = std::chrono::steady_clock;
  auto lastSpaceTime = Clock::now() - std::chrono::seconds(10);

  // erases the display and move the cursor to the start position
  // ansi magic
  std::cout
      << "\033[2J\033[H";
  renderer.render(canvas);

  // TOOLS
  ToolInput toolInput;
  PaintTool pencil(0, true), eraser(255, false); // the last property is the value change property
  RectTool rectangle(0, true);

  // TOOLBAR
  Toolbar toolbar({&pencil, &eraser, &rectangle});
  toolbar.setTool(0);
  Tool *initialTool = toolbar.getTool();
  int toolVal = initialTool->getVal();
  canChange = initialTool->canChange();

  while (running)
  {
    currTool = toolbar.getTool();
    IptEvent event;
    while (true) // the main loop for everything
    {
      event = input.getIpt();
      if (event.key == 19)
      {
        if (config.outputPath.size() > 4) // 4 because .txt
          saveDrawing(renderer, canvas, config);
        else
          promptSave(renderer, canvas, config, input);

        break;
      }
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
            // only draw the rectangle once we release it, i might have a seperate variable for this later on for shape tools
            // intstead of just == &rectangle
            updateToolInput(toolInput, sX, sY, cX, cY, toolVal, toolSize, toolBlur);
            currTool->run(canvas, toolInput);
          }
          drawing = false;
        }
        // rectanglephobic :O :O :O :O
        if (drawing && currTool != &rectangle)
        {
          updateToolInput(toolInput, sX, sY, cX, cY, toolVal, toolSize, toolBlur);
          currTool->run(canvas, toolInput);
        }

        // space holding detection, its for chaninging the brush's value
        auto msSinceSpace = std::chrono::duration_cast<std::chrono::milliseconds>(
                                Clock::now() - lastSpaceTime)
                                .count();
        bool spaceHeld = (msSinceSpace < 600);
        if (spaceHeld)
        {
          if (canChange) // erasers cant change value lol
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

        case 'q': // quit, this will also prevent from the terminal being flooded with mouse inputs
          running = false;
          std::cout << "\033[?1049l" << std::flush;
          break;
        }
      }
      updateToolInput(toolInput, sX, sY, cX, cY, toolVal, toolSize, toolBlur);
    }
    if (canvasChanged)
    {
      // only refreshes when the canvas changed, that's why u cant see ur cursor at the start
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
      // some larp information
      if (!paused)
      {
        renderer.render(preview);
        std::cout << "\r\033[2K"
                  << "\033[30;107m Q \033[0m QUIT | "
                  << "\033[30;107m ^S \033[0m WRITE TO FILE"
                  << " || \033[30;107m Size \033[0m " << toolSize
                  << " | \033[30;107m Blur \033[0m " << toolBlur
                  << " | \033[30;107m Brightness \033[0m " << toolVal
                  << std::flush;
        canvasChanged = false; // optimization
      }
    }
  }
}