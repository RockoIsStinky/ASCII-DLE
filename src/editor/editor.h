#include "tool.h"

class Editor
{
public:
  void run();
  void updateToolInput(ToolInput &input, int sX, int sY, int cX, int cY, int val, int rad, float blur);

private:
  float toolBlur = 0.0f;

  bool running = false;
  bool drawing = false;
  bool canChange = false;

  Tool *currTool = nullptr;

  bool canvasChanged = false; // optimziation is my passion (larp)

  int toolSize = 0;
  int cX = 0, cY = 0; // cursor X cursor Y
  int sX = 0, sY = 0;
};