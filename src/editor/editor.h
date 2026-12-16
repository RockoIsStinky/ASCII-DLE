class Editor
{
public:
  void run();

private:
  bool running = false;
  bool drawing = false;
  int toolSize = 0;
  int cX = 0; // cursr X
  int cY = 0; // cursor Y
};