class Editor
{
public:
  void run();

private:
  float toolBlur = 0.0f;
  bool running = false;
  bool drawing = false;
  bool canChange = false;

  bool canvasChanged = false; // optimziation is my passion (larp)

  int toolSize = 0;
  int cX = 0; // cursr X
  int cY = 0; // cursor Y
};