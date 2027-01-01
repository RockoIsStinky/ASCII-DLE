#include "lassoFill.h"

LassoFill::LassoFill(uint8_t val, bool changeable) : val(val), changeable(changeable) {}

void LassoFill::run(Canvas &canvas, const ToolInput &input)
{
  // aabb is abused
  // adapted from ptp segment distance * capsule sdf
  float rad = input.rad / 2.0f;
  float radSq = rad * rad;

  int dX = input.cX - input.sX;
  int dY = input.cY - input.sY;
  float lenSq = (dX * input.xScale) * (dX * input.xScale) +
                (dY * input.yScale) * (dY * input.yScale);

  // aabb strikes once again, most aabb applications that you are going to see is just to set a range for the loops
  // so less passes = faster (a tiny tiny tiny bit)
  int xMin = std::max(0, static_cast<int>(std::floor(std::min(input.sX, input.cX) - rad / input.xScale)));
  int xMax = std::min(canvas.getSizeX() - 1, static_cast<int>(std::ceil(std::max(input.sX, input.cX) + rad / input.xScale)));
  int yMin = std::max(0, static_cast<int>(std::floor(std::min(input.sY, input.cY) - rad / input.yScale)));
  int yMax = std::min(canvas.getSizeY() - 1, static_cast<int>(std::ceil(std::max(input.sY, input.cY) + rad / input.yScale)));
  for (int pY = yMin; pY <= yMax; pY++)
  {
    for (int pX = xMin; pX <= xMax; pX++)
    {
      float pxTrue = (pX - input.sX) * input.xScale;
      float pyTrue = (pY - input.sY) * input.yScale;

      float dxTrue = dX * input.xScale;
      float dyTrue = dY * input.yScale;
      // if it was ints, diagonal would explode (acording to the formula)
      float t = (lenSq == 0) ? 0.0f : std::clamp(static_cast<float>(pxTrue * dxTrue + pyTrue * dyTrue) / lenSq, 0.0f, 1.0f); // division by 0 go nono
      float closestX = dxTrue * t;
      float closestY = dyTrue * t;

      float distSq = (pxTrue - closestX) * (pxTrue - closestX) +
                     (pyTrue - closestY) * (pyTrue - closestY);
      if (distSq <= radSq)
      {
        // sdf + smoothstep falloff
        float dist = std::sqrt(distSq);
        // calculate the falloff via the og formula
        float smoothstep = 0.0f;

        if (input.blur > 0.0f)
        {
          float fade = std::clamp(
              (dist - (rad - input.blur)) / input.blur,
              0.0f, 1.0f);

          smoothstep = fade * fade * (3.0f - 2.0f * fade);
        }

        int targetVal = input.blur > 0.0f
                            ? static_cast<int>(val + (255 - 2 * val) * smoothstep)
                            : val; // 255 * by smoothstep since 255 is the background color
        int currentPx = canvas.getPx(pX, pY);

        if ((val < 128 && targetVal < currentPx) || (val >= 128 && targetVal > currentPx))
        { // so the fade wont overlap the previously painted pixels
          canvas.setPx(pX, pY, targetVal);
        }
      }
    }
  }
}