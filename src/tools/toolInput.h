#pragma once

struct ToolInput
{
  // the input that the tool receives
  int sX, sY;            // the position of mouse when first clicked
  int cX, cY;            // the current position of mouse
  int val;               // color (kinda more like brightness)
  int rad;               // size
  float blur;            // fade radius / falloff / border radius, depends on the tool
  float xScale = 0.833f; // the scale (1 /  (2 - 1.8) = 8.333....)
  float yScale = 1.8f;   // line height > letter spacing, that's why we have theese scales ^
};