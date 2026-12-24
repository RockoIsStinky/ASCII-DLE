#include "rectTool.h"
#include <algorithm>
#include <cmath>

RectTool::RectTool(uint8_t val, bool changeable)
    : val(val), changeable(changeable)
{
}

void RectTool::run(Canvas &canvas, const ToolInput &input)
{
  canvas.setArea(input.sX, input.sY, input.cX, input.cY, input.val);
}