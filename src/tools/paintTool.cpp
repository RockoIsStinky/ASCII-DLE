#include "paintTool.h"
#include <algorithm>
#include <cmath>

PaintTool::PaintTool(uint8_t val, bool changeable)
    : val(val), changeable(changeable)
{
}

void PaintTool::run(Canvas &canvas, const ToolInput &input)
{

  int rad = input.rad;
  int val = input.val;
  float blur = input.blur;

  float xScale = 1.2f;
  float yScale = 1.8f;
  // ok so i was high while commenting ts, looking back i don't even know what im saying
  // we dont have a 1:1 aspect ratio because the line height is larger than letter spacing
  // so without different scaling for x and y, the canvas would be stretched :D
  // i dont wanna loop every frame, so we make boundaries
  int xMax = std::min<int>(canvas.getSizeX() - 1, input.cX + std::ceil(rad * xScale)); // why tf does prettier format the comments like that!?
  int xMin = std::max<int>(0, input.cX - std::ceil(rad * xScale));                     // casting or error oh nononono
  int yMin = std::max<int>(0, input.cY - std::ceil(rad * yScale));                     // new line > letter spacing so bro looks streched
  int yMax = std::min<int>(canvas.getSizeY() - 1, input.cY + std::ceil(rad * yScale)); // this accounts for dat thang

  float radSquared = rad * rad;
  float softness = std::min(1.0f, std::max(0.0f, blur / 10.0f));
  float fadeWidth = rad * softness;
  float innerRadius = rad - fadeWidth;

  for (int pY = yMin; pY <= yMax; pY++)
  {
    for (int pX = xMin; pX <= xMax; pX++)
    {
      float dX = (pX - input.cX) / xScale;
      float dY = (pY - input.cY) * yScale;

      float dist = dX * dX + dY * dY;
      if (dist < radSquared)
      {
        float r = std::sqrt(dist);
        float fade = 0.0f;
        if (fadeWidth > 0.0f)
        {
          fade = (r - innerRadius) / fadeWidth;
          fade = std::min(1.0f, std::max(0.0f, fade));
          // slimes out creases and hard edges, smoothstep s-curve
          fade = fade * fade * (3.0f - 2.0f * fade);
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
