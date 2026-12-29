#include "rectTool.h"

RectTool::RectTool(uint8_t val, bool changeable)
    : val(val), changeable(changeable)
{
}

void RectTool::run(Canvas &canvas, const ToolInput &input)
{
  // distance to an aabb, get a bounding box so we can have less passes
  // clamp so no segmentation fault
  int minX = std::clamp(std::min(input.sX, input.cX), 0, canvas.getSizeX() - 1);
  int maxX = std::clamp(std::max(input.sX, input.cX), 0, canvas.getSizeX() - 1);
  int minY = std::clamp(std::min(input.sY, input.cY), 0, canvas.getSizeY() - 1);
  int maxY = std::clamp(std::max(input.sY, input.cY), 0, canvas.getSizeY() - 1);

  float xScale = 1.2f;
  float yScale = 1.8f;

  float maxRadX = ((maxX - minX) / 2) / xScale;
  float maxRadY = ((maxY - minY) / 2) * yScale;
  float r = std::max(0.0f, std::min({static_cast<float>(input.blur), maxRadX, maxRadY}));
  float rSquared = r * r;

  int rx = static_cast<int>(std::ceil(r * xScale));
  int ry = static_cast<int>(std::ceil(r / yScale));

  int inMinX = minX + rx;
  int inMaxX = maxX - rx;
  int inMinY = minY + ry;
  int inMaxY = maxY - ry;
  // so no segmentation fault, we gotta clamp it

    for (int pY = minY; pY <= inMinY; pY++)
  {
    int offY = inMinY - pY;
    float dY = offY * yScale;

    for (int pX = minX; pX <= inMinX; pX++)
    {
      int offX = inMinX - pX;
      float dX = offX / xScale;

      if ((dX * dX + dY * dY) <= rSquared) // dist formula
      {
        // corners
        canvas.setPx(inMinX - offX, inMinY - offY, input.val);
        canvas.setPx(inMaxX + offX, inMinY - offY, input.val);
        canvas.setPx(inMinX - offX, inMaxY + offY, input.val);
        canvas.setPx(inMaxX + offX, inMaxY + offY, input.val);
      }
    }
  }

  // fill
  if (inMinX + 1 < inMaxX)
    canvas.setArea(inMinX + 1, minY, inMaxX, maxY + 1, input.val); // center

  if (inMinY + 1 < inMaxY)
  {
    canvas.setArea(minX, inMinY + 1, inMinX + 1, inMaxY, input.val); // left
    canvas.setArea(inMaxX, inMinY + 1, maxX + 1, inMaxY, input.val); // right
  }
}