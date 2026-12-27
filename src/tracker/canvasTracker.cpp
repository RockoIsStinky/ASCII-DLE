#include "canvasTracker.h"

void Tracker::save(const Canvas &canvas)
{
  // save it to the undo stack and clear the redo stack since you can only redo ur undoes lol
  undoStack.push_back(canvas);
  redoStack.clear();
}

void Tracker::undo(Canvas &canvas)
{ // making sure to appended it to redo to account for undo-ing your undoes :D
  if (undoStack.size() <= 1)
    return; // safety first!!
  redoStack.push_back(undoStack.back());
  undoStack.pop_back();
  canvas.setCanvas(undoStack.back());
}

void Tracker::redo(Canvas &canvas)
{
  if (redoStack.empty())
    return;
  undoStack.push_back(redoStack.back());
  redoStack.pop_back();
  canvas.setCanvas(undoStack.back());
}