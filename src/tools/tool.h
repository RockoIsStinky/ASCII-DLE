
#pragma once

#include "canvas.h"
#include "toolInput.h"

class Tool
{
public:
  virtual ~Tool() = default;
  virtual void run(Canvas &canvas, const ToolInput &input) = 0;

  virtual int getVal() const = 0;
  virtual bool canChange() const = 0;
  virtual bool releaseBased() const = 0;
};