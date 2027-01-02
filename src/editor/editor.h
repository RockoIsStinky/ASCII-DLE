// pencil = 0, eraser = 255
#include "input.h"
#include "renderer.h"
#include "canvas.h"

// tracker
#include "canvasTracker.h"

// wow cool layout
#include "layout.h"

// tool handlers
#include "toolInput.h"
#include "paintTool.h"
#include "rectTool.h"
#include "lineTool.h"
#include "lassoFill.h"
#include "fillTool.h"

// toolbar
#include "toolbar.h"

// needed libs
#include <stdio.h>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <chrono>

#include <string>
#include <sys/ioctl.h>
#include <unistd.h>

#include <readline/readline.h>
#include "../CLI/init.h" // for CLI initialization

class Editor
{
public: // pog
  void run(Config &config, std::string ramp);
  void setText(int ipt[3]);
  void setBackground(int ipt[3]);
  void updateToolInput(ToolInput &input, int sX, int sY, int cX, int cY, int val, int rad, float blur);
  void saveDrawing(const Canvas &canvas, Config &config);
  void promptSave(const Canvas &canvas, Config &config);
  void renderWindow(const Renderer &renderer, const Canvas &canvas, Config &config);
  IptEvent getControls();

private:
  int toolSize = 0;
  int toolVal = 0;
  float toolBlur = 0.0f;

  bool paused = false;

  bool running = false;
  bool drawing = false;
  bool canChange = false;

  Tool *currTool = nullptr;

  bool canvasChanged = false; // for optimization

  int cX = 0, cY = 0; // cursor X cursor Y
  int sX = 0, sY = 0; // start X start Y
};