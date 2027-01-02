// the main code that runs everythang
#include "editor.h"

// making variables global so no passes are needed
Renderer renderer;
Input input;
Tracker tracker;

// TOOLS
ToolInput toolInput;
PaintTool pencil(0, true), eraser(255, false); // the last property is the value change property
RectTool rectangle(0, true);
LineTool line(0, true);
LassoFill lassoFill(0, true);
FillTool fillTool(0, true);

// TOOLBAR
Toolbar toolbar({&pencil, &eraser, &line, &fillTool, &rectangle, &lassoFill});

Tool *initialTool = toolbar.getTool();
int toolVal = initialTool->getVal();

// for holding detection
using Clock = std::chrono::steady_clock;
auto lastSpaceTime = Clock::now() - std::chrono::seconds(10);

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
void Editor::setText(int ipt[3])
{ // color setters go brrr, rgb gives me direct conversion, although i would prefer hsv
  int r = ipt[0], g = ipt[1], b = ipt[2];
  std::cout << "\033[38;2;" << r << ";" << g << ";" << b << "m";
}
void Editor::setBackground(int ipt[3])
{
  char buf[32];
  int r = ipt[0], g = ipt[1], b = ipt[2];
  snprintf(buf, sizeof(buf), "\033]11;rgb:%02x/%02x/%02x\007", r, g, b);
  std::cout << buf << "\033[2J\033[H" << std::flush;
}
void Editor::saveDrawing(const Canvas &canvas, Config &config)
{
  std::string saveStr = renderer.getFrame(canvas);
  if (config.outputPath[0] == '~')
  {
    config.outputPath.replace(0, 1, std::getenv("HOME"));
  } // ~ means home, we gotta redirect for sum reason
  std::ofstream outFile(config.outputPath);
  if (!outFile.is_open())
  {
    std::cerr << "error: could not create file :(\n";
  }
  outFile << saveStr;
  outFile.close();
}
void Editor::promptSave(const Canvas &canvas, Config &config)
{
  paused = true;
  std::string path;

  input.disableRaw(); // so we can navigate n input normally

  setText(config.tCol);

  // all the ansi is to stop the mouse tracking(3l and 6l) and show cursor
  std::cout << "\r\033[2K"
            << "\033[?1003l"
            << "\033[?1006l"
            << "\033[?25h"
            << std::flush;
  char *rawPath = readline("\033[7m Enter file path (.txt): \033[0m");
  if (rawPath)
  {
    path = rawPath;
    free(rawPath);
  }
  input.enableRaw(); // get the input

  std::cout << "\033[?1003h"
            << "\033[?1006h"
            << "\033[?25l"
            << std::flush;

  paused = false; // resets the pausing
  if (!path.empty())
  {
    config.outputPath = path;
    saveDrawing(canvas, config);
  }
}
IptEvent Editor::getControls()
{
  IptEvent event = ::input.getIpt();
  canvasChanged = true;
  char key = event.key;

  // mouse inputs
  if (event.isMouse)
  { // js flashbacks nonono

    cX = event.x - 1;
    cY = event.y - 1;
    if (event.pressed)
    { // update the cursor pos
      drawing = true;
      sX = cX;
      sY = cY;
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
      std::cout << "\033[?25h\033[?1049l" << std::flush;
      break;
    }
  }
  updateToolInput(toolInput, sX, sY, cX, cY, toolVal, toolSize, toolBlur);
  return event;
}

void Editor::renderWindow(const Renderer &renderer, const Canvas &canvas, Config &config)
{
  std::string nameBar = " " + std::to_string(config.w) + "x" + std::to_string(config.h);
  centerAlign(nameBar, config.w);
  highlight(nameBar);
  std::cout << "\033[H"
            << "\033[7m" + nameBar + "\033[0m";
  setText(config.tCol);
  renderer.render(canvas);
}

void Editor::run(Config &config, std::string ramp)
{
  input.initInput();
  renderer.setRamp(ramp);
  // Starter configs;
  toolbar.setTool(0);
  canChange = initialTool->canChange();
  // 150 x 50 default
  Canvas canvas(config.w, config.h, 255);
  tracker.save(canvas); // so we can undo the first draw
  // init background color
  setBackground(config.bCol);
  setText(config.tCol);
  // set my variables so everything wont get messed up once loop starts
  toolSize = 3;
  toolBlur = 0.0f;
  running = true;
  drawing = false;
  // erases the display and move the cursor to the start position
  std::cout << "\033[2J\033[?25l\033[1B"; // move the cursor down 1 so we can show the neat bar and hide the cursor also
  renderWindow(renderer, canvas, config);

  while (running)
  {
    currTool = toolbar.getTool();
    IptEvent ev;
    while (true) // the main loop for everything
    {
      ev = getControls();
      if (paused)
        break;
      if (ev.key == 19)
      {
        (config.outputPath.size() > 4) ? saveDrawing(canvas, config) : promptSave(canvas, config);
        break;
      }
      else if (ev.key == 26) // CTRL+Z
      {
        tracker.undo(canvas);

        break;
      }
      else if (ev.key == 25) // CTRL+Y
      {
        tracker.redo(canvas);
        break;
      }
      else if (ev.key == 0 && !ev.isMouse)
        break;
      canvasChanged = true;
      if (ev.isMouse)
      {
        if (ev.released)
        {
          if (currTool->releaseBased())
          {
            // only draw the rectangle once we release it, i might have a seperate variable for this later on for shape tools
            // intstead of just == &rectangle
            updateToolInput(toolInput, sX, sY, cX, cY, toolVal, toolSize, toolBlur);
            currTool->run(canvas, toolInput);
          }
          drawing = false;
          tracker.save(canvas);
        }
        // rectanglephobic :O :O :O :O
        if (drawing && !currTool->releaseBased())
        {
          updateToolInput(toolInput, sX, sY, cX, cY, toolVal, toolSize, toolBlur);
          currTool->run(canvas, toolInput);
        }
      }
    }
    if (canvasChanged)
    {
      Canvas preview = canvas;
      // only refreshes when the canvas changed, that's why u cant see ur cursor at the start
      if (currTool->releaseBased())
      {

        updateToolInput(toolInput, (drawing) ? sX : (cX), (drawing) ? sY : (cY), cX, cY, toolVal, toolSize, toolBlur);
        currTool->run(preview, toolInput);
      }
      else
      {
        updateToolInput(toolInput, cX, cY, cX, cY, toolVal, toolSize, toolBlur);
        currTool->run(preview, toolInput);
      }
      // some larp information
      renderWindow(renderer, preview, config);

      std::string bottomBar = highlight(" Q ") + " QUIT | " + highlight(" ^Z ") + " UNDO | " + highlight(" ^Y ") + " REDO | " + highlight(" ^S ") + " WRITE TO FILE || " + highlight(" SIZE ") + " " + std::to_string(toolSize) + " " + highlight(" SOFTNESS ") + " " + std::to_string(toolBlur).substr(0, 3) + " " + highlight(" VALUE ") + " " + std::to_string(toolVal);
      wrap(bottomBar, config.w);
      centerAlign(bottomBar, config.w);

      std::cout << "\r\033[J" << bottomBar << std::flush;
      canvasChanged = false; // optimization
    }
  }
}