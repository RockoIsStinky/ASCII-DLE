#include "toolbar.h"
// self explanatory
Toolbar::Toolbar(std::vector<Tool *> tools)
    : tools(tools), toolIdx(0)
{
}

int Toolbar::getIdx() const
{
  return toolIdx;
}

std::vector<Tool *> Toolbar::getTools() const
{
  return tools;
}
bool Toolbar::hasTool(int idx) const
{ 
  return idx >= 0 && idx < static_cast<int>(tools.size());
}
Tool *Toolbar::getTool() const
{
  return tools[toolIdx];
}
void Toolbar::swapTool(int idx)
{
  if (hasTool(idx))
    toolIdx = idx;
}
void Toolbar::setTool(int idx)
{
  if (hasTool(idx))
    toolIdx = idx;
}
