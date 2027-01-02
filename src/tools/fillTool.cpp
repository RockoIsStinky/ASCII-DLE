#include "fillTool.h"

FillTool::FillTool(uint8_t val, bool changeable) : val(val), changeable(changeable) {}

int dirX[4] = {-1, 1, 0, 0};
int dirY[4] = {0, 0, -1, 1};

void FillTool::run(Canvas &canvas, const ToolInput &input)
{ // the fill method here is iterative bfs
  // i considered well known alg like flood fill
  if (!canvas.inCanvas(input.sX, input.sY))
    return;
  int currVal = canvas.getPx(input.sX, input.sY);
  if (input.val == currVal)
    return;

  std::vector<int> queueX;
  std::vector<int> queueY;

  queueX.push_back(input.sX);
  queueY.push_back(input.sY);
  canvas.setPx(input.sX, input.sY, input.val);

  size_t head = 0;
  while (head < queueX.size())
  {
    int x = queueX[head];
    int y = queueY[head];
    head++;
    for (int i = 0; i < 4; i++)
    {
      int nX = x + dirX[i];
      int nY = y + dirY[i];
      if (!canvas.inCanvas(nX, nY))
        continue;
      if (canvas.getPx(nX, nY) == currVal)
      {
        canvas.setPx(nX, nY, input.val);
        queueX.push_back(nX);
        queueY.push_back(nY);
      }
    }
  }
}