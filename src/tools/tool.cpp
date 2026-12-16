#include <tool.h>
#include <cmath>
#include <algorithm>

Tool::Tool(int rad, int val) : rad(rad), val(val)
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

void Tool::draw(Canvas &canvas, int x, int y, int rad, int val)
{
  float xScale = 1.2f;
  float yScale = 1.8f;
  // i dont wanna loop every frame, so we make boundaries
  int xMax = std::min<int>(canvas.getSizeX() - 1, x + std::ceil(rad * xScale)); // why tf does prettier format the comments like that!?
  int xMin = std::max<int>(0, x - std::ceil(rad * xScale));                     // casting or error oh nononono
  int yMin = std::max<int>(0, y - std::ceil(rad * yScale));                     // new line > letter spacing so bro looks streched
  int yMax = std::min<int>(canvas.getSizeY() - 1, y + std::ceil(rad * yScale)); // this accounts for dat thang

  float radSquared = rad * rad;

  for (int pY = yMin; pY <= yMax; pY++)
  {
    for (int pX = xMin; pX <= xMax; pX++)
    {
      float dX = (pX - x) / xScale;
      float dY = (pY - y) * yScale;

      float dist = dX * dX + dY * dY;
      if (dist < radSquared)
      {
        float t = dist / radSquared;
        float fadeWidth = 4.0f * (1.0f - std::sqrt(0.5f));             // 4.0f is the default px size for 0.5f
        float fadeStart = 1.0f - (fadeWidth * fadeWidth) / radSquared; // dynamic bluring, might change later q2
        float fade = (t - fadeStart) / (1.0f - fadeStart);

        if (fade < 0.0f)
          fade = 0.0f;
        if (fade > 1.0f)
          fade = 1.0f;

        int edgeVal = 255 - val;
        int targetVal = (int)(val + fade * (edgeVal - val));
        int currentPx = canvas.getPx(pX, pY);
        if ((val < 128 && targetVal < currentPx) || (val >= 128 && targetVal > currentPx))
        {
          canvas.setPx(pX, pY, targetVal); // if its smalelr than the distance then we draw it
        }
      }
    }
  }
}
