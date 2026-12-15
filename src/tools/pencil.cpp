#include <tool.h>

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