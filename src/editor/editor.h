#include "tool.h"
#include "canvas.h"
#include "input.h"
#include "renderer.h"
#include "../CLI/init.h" // for CLI initialization

class Editor
{
public: // pog
  void run(Config &config);
  void setText(int r, int g, int b);
  void setBackground(int r, int g, int b);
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