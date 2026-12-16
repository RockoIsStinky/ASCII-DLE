#pragma once
#include "tool.h"
#include <vector>

class Toolbar
{
public:
  Toolbar(std::vector<Tool> tools) : tools(tools) {}
  void swapTool(int idx);
  void setTool(int idx);
  bool hasTool(int idx) const;
  std::vector<Tool> getTools() const;
  Tool getTool() const;
  int getIdx() const;

private:
  int toolIdx = 0;
  std::vector<Tool> tools;
};
