#pragma once

#include <cstdint>
#include <algorithm>
#include <cmath>

#include "tool.h"
#include "toolInput.h"
#include "canvas.h"

class PaintTool : public Tool
{
public:
  PaintTool(uint8_t val, bool changeable = true);
  void run(Canvas &canvas, const ToolInput &input) override;
  int getVal() const override { return val; }
  bool canChange() const override { return changeable; }
  bool releaseBased() const override { return isReleasedBased; }

private:
  uint8_t val = 0;
  bool isReleasedBased = false;
  bool changeable = true;
};