#pragma once
#include <vector>
#include "tool.h"

class Toolbar
{
public:
  // constructor
  Toolbar(std::vector<Tool *> tools);

  // GETTERS
  int getIdx() const;
  std::vector<Tool *> getTools() const;
  bool hasTool(int idx) const;
  Tool *getTool() const;

  // SETTERS
  void swapTool(int idx);
  void setTool(int idx);

private:
  std::vector<Tool *> tools;
  int toolIdx = 0;
};
