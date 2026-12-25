#pragma once
#include "canvas.h"
#include <vector>

class Tracker
{
public:
  void save(const Canvas &canvas);
  void undo(Canvas &canvas);
  void redo(Canvas &canvas);

private:
  std::vector<Canvas> redoStack; // stacks
  std::vector<Canvas> undoStack;
};