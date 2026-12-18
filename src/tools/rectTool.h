#pragma once

#include <cstdint>
#include "tool.h"
#include "toolInput.h"
#include "canvas.h"

class RectTool : public Tool
{
public:
  RectTool(uint8_t val, bool changeable = true);
  void run(Canvas &canvas, const ToolInput &input) override;
  int getVal() const override { return val; }
  bool canChange() const override { return changeable; }

private:
  uint8_t val = 0;
  bool changeable = true;
};