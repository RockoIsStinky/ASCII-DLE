#include "tool.h"
#include <cmath>
#include <algorithm>

Tool::Tool(int rad, int val, bool valChange) : rad(rad), val(val), valChange(valChange)
{
}

int Tool::getRad() const
{
  return rad;
}
uint8_t Tool::getVal() const
{
  return val;
}

bool Tool::canChange() const
{
  return valChange;
}

void Tool::draw(Canvas &canvas, int x, int y, int rad, int val, float blur)
{
  float xScale = 1.2f;
  float yScale = 1.8f;
  // i dont wanna loop every frame, so we make boundaries
  int xMax = std::min<int>(canvas.getSizeX() - 1, x + std::ceil(rad * xScale)); // why tf does prettier format the comments like that!?
  int xMin = std::max<int>(0, x - std::ceil(rad * xScale));                     // casting or error oh nononono
  int yMin = std::max<int>(0, y - std::ceil(rad * yScale));                     // new line > letter spacing so bro looks streched
  int yMax = std::min<int>(canvas.getSizeY() - 1, y + std::ceil(rad * yScale)); // this accounts for dat thang

  float radSquared = rad * rad;
  float softness = std::min(1.0f, std::max(0.0f, blur / 10.0f));
  float fadeWidth = rad * softness;
  float innerRadius = rad - fadeWidth;

  for (int pY = yMin; pY <= yMax; pY++)
  {
    for (int pX = xMin; pX <= xMax; pX++)
    {
      float dX = (pX - x) / xScale;
      float dY = (pY - y) * yScale;

      float dist = dX * dX + dY * dY;
      if (dist < radSquared)
      {
        float r = std::sqrt(dist);
        float fade = 0.0f;
        if (fadeWidth > 0.0f)
        {
          fade = (r - innerRadius) / fadeWidth;
          fade = std::min(1.0f, std::max(0.0f, fade));
        }

        int edgeVal = 255 - val;
        int targetVal = (int)(val + fade * (edgeVal - val));
        int currentPx = canvas.getPx(pX, pY);

        if ((val < 128 && targetVal < currentPx) || (val >= 128 && targetVal > currentPx))
        {
          canvas.setPx(pX, pY, targetVal);
        }
      }
    }
  }
}
