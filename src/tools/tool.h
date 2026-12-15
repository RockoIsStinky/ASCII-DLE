#include <cstdint>

class Tool
{
public:
  Tool(int rad, int val = 0);
  int getRad() const;
  uint8_t getVal() const;

private:
  int rad;
  uint8_t val;
};