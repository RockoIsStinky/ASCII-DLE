#include "cli.h"
#include "init.h"
#include "editor.h"
#include "layout.h"

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unistd.h>

std::string title = R"art(
 /█▀▀█     /███    /████    /███    /███            /███     /█      /█▀▀▀
│ ▓▓▓▓    │ ▓_/   │ ▓__/   │/_▓/   │/_▓/    /███   │-▓_/▓   │ ▓     │ ▓▓▓▓  
│ ▒_/▒    │/_▒    │ ▒       │ ▒     │ ▒    │ ▒▒▒   │ ▒│ ▒   │ ▒     │ ▒_/  
│ ░│ ░    /░░░    │ ░░░░    /░░░    /░░░   │/__/   │ ░░░/   │ ░░░   │ ░░░░ 
│_/|_/   │/__/    │/___/   │/__/   │/__/           │/__/    │/__/   │/___/ 
)art";

std::string defRamp = "$@B%8&WM#*oahkbdpqwmZO0QLCJUYXzcvunxrjft/|()1{}[]?-_+~<>i!lI:. ";

void CLI::run(int argc, char *argv[])
{
  defRamp = loadRamp(defRamp);
  if (argc >= 2)
  {
    std::string command = argv[1];
    if (command == "help" || command == "h")
    {
      help();
      return;
    }
    else if (command == "canvas" || command == "new")
    {
      Initializer initializer;
      Config config = initializer.parse(argc - 2, argv + 2);
      Editor editor;
      editor.run(config, defRamp);
      return;
    }
    else if (command == "ramp")
    {
      // having multiple ramp options would be nice
      editRamp();
      saveRamp(defRamp);
      return;
    }
  }
  else if (argc < 2)
  {
    info();
    return;
  }
  Initializer initializer;
  Config config = initializer.parse(argc - 1, argv + 1);
  Editor editor;
  editor.run(config, defRamp);
}
void CLI::help()
{
  std::cout << '\n'
            << title << '\n'
            << highlight(" you gotta admit, this ascii title is hella tuff ") << '\n'
            << "\n \033[7m USAGE \033[0m\n"
            << "  asciidle (canvas or new) [rows] [columns] | [bgCol] [textCol] | [path/to/savefile.txt] \n"
            << "\n \033[7m ARGS - OPTIONAL  \033[0m\n"
            << "  [rows]                 Canvas width in characters (default: 150) \n"
            << "  [columns]              Canvas height in characters (default: 50) \n"
            << "  [bgCol]                Background color: \"rgb(r, g, b)\" or \"hsv(h, s, v)\"\n"
            << "  [textCol]              Text color: \"rgb(r, g, b)\" or \"hsv(h, s, v)\"\n"
            << "  [path/to/savefile.txt] The path to where your ascii file will be saved \n"
            << "\n \033[7m CONTROLS \033[0m \n"
            << "  Key 1: Pencil, Key 2: Eraser, Key 3: Line, Key 4: Fill, Key 5: Rectangle, Key 6: Laso Fill \n"
            << "  Scroll: Tool Size, Space + Scroll: Tool's Brightness / Value, ^ + Scroll: Tool's Softness \n"
            << "\n \033[7m OPTIONS \033[0m \n"
            << "  ascii-dle help or h:        Show this help message \n"
            << "  ascii-dle ramp:             This lets you choose your ascii ramp \n"
            << "  ascii-dle:                  Show current version & info\n"
            << "\n \033[7m EXAMPLES \033[0m \n"
            << "  ascii-dle canvas 150 50 20 90 255 255 255 255 retro.txt  150x50 Retro Blue Background & White Text Canvas\n"
            << "  ascii-dle canvas 300 10                                  300x10 Wide Canvas with default terminal colors\n"
            << "  ascii-dle canvas 50 50                                   50x50 Small Canvas with default terminal colors\n"
            << "  ascii-dle canvas max max bigcanvas.txt                   Max terminal size with default terminal colors\n"
            << "  ascii-dle canvas 150 50 0 0 0 255 255 255 noir.txt       150x50 Pure Black N White\n"
            << "  ascii-dle canvas 150 50 255 255 255                      150x50 White background \n\n";
}

void CLI::editRamp()
{
  std::cout << "\n\n" + highlight(" RAMP OPTIONS ") +
                   "\n\n 16 hybrid: █@#%*▓▒░+=-:. " +
                   "\n 16 blocks: █▛▜▙▟▌▐▀▄▓▒░●•∙ " +
                   "\n 16 ascii: $@B%8WM#*oahbd:. " +
                   "\n\n 32 hybrid: █$@B%8&WM#▓▒░*oahkbdpqwmZO0+-:.' " +
                   "\n 32 blocks: █▛▜▙▟▌▐▀▄▆▅▃▓▒░▂▁●◉◎○•∙·;:~-='` " +
                   "\n 32 ascii: $@B%8&WM#*oahkbdpqwmZO0QLCJUY+:. " +
                   "\n\n 64 hybrid: █$@B%8&WM#▓▒░*oahkbdpqwmZO0QLCJUYXzcvunxrjft/|()1{}[]?-_+~<>:. " +
                   "\n 64 blocks: █▇▉▛▜▙▟▓▆▊▒▄▝▘▂▎▌▐▀▞▚▃▍▋▅●◖◗◕◆■◐◑◒◓◉◈▣▤▥▦▧▨▩◎◊□◌◍░▖▗•◦∙·∘°˙'`. " +
                   "\n 64 ascii: $@B%8&WM#*oahkbdpqwmZO0QLCJUYXzcvunxrjft/|()1{}[]?-_+~<>i!lI:. " +
                   "\n default: @$B%8&WM#ZO0QLCJUYX*hkoabdpqwmzcvunxrjft/|()1{}[]?-_+~<>i!lI:. \n\n";

  std::string opt;
  std::cout << "enter the name of the ramp or a new ramp: " << std::flush;
  std::getline(std::cin, opt);

  if (opt == "16 hybrid")
    defRamp = "█@#%*▓▒░+=-:. ";
  else if (opt == "16 blocks")
    defRamp = "█▛▜▙▟▌▐▀▄▓▒░●•∙ ";
  else if (opt == "16 ascii")
    defRamp = "$@B%8WM#*oahbd:. ";
  else if (opt == "32 hybrid")
    defRamp = "█$@B%8&WM#▓▒░*oahkbdpqwmZO0+-:.' ";
  else if (opt == "32 blocks")
    defRamp = "█▛▜▙▟▌▐▀▄▆▅▃▓▒░▂▁●◉◎○•∙·;:~-='` ";
  else if (opt == "32 ascii")
    defRamp = "$@B%8&WM#*oahkbdpqwmZO0QLCJUY+:. ";
  else if (opt == "64 hybrid")
    defRamp = "█$@B%8&WM#▓▒░*oahkbdpqwmZO0QLCJUYXzcvunxrjft/|()1{}[]?-_+~<>:. ";
  else if (opt == "64 ascii")
    defRamp = "$@B%8&WM#*oahkbdpqwmZO0QLCJUYXzcvunxrjft/|()1{}[]?-_+~<>i!lI:. ";
  else if (opt == "64 blocks")
    defRamp = "█▇▉▛▜▙▟▓▆▊▒▄▝▘▂▎▌▐▀▞▚▃▍▋▅●◖◗◕◆■◐◑◒◓◉◈▣▤▥▦▧▨▩◎◊□◌◍░▖▗•◦∙·∘°˙'`. ";
  else if (opt == "default")
    defRamp = "@$B%8&WM#ZO0QLCJUYX*hkoabdpqwmzcvunxrjft/|()1{}[]?-_+~<>i!lI:. ";
  else
    defRamp = opt;

  std::cout << "ramp set to: " << defRamp << "\n\n";
}
void CLI::info()
{
  std::string featuredArt = R"art(@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@Bdu-^                         
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@#0|I                        
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@qf!.                      
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@wtI                      
@@@@@@@@@@@@@@@@@@@@@@@@@{   {@@@@@8Q}^                     
@@@@@@@@@@@@@@@@@@@@@@@@\     \@@@@@kx!.                    
@@@@@@@@@@@@@@@@@@@@@@@@@{   {@@@@@@%Y_'                    
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@#J?`                    
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%Y_'                    
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@kx!.                    
@@@@@@@@@@@@@@@@@@@@@@@@@@\ \@@@@@@8Q}^                     
@@@@@@@@@@@@@@@@@@@@@@@@\  \@@@@@@@wtI                      
@@@@@@@@@@{   {@@@@@@\    \@@@@@@@qf!.                      
@@@@@@@@@\     \@@@@\   \@@@@@@@#0|I                       .
@@@@@@@@@@{   {@@@@@@@@@@@@@@@Bdu-^                      Ixb
@@@@@@@@@@@@@@@@@@@@@@@@@@@@8pv],                       +m@@
kB@@@@@@@@@@@@@@@@@@@@@@@BkCt~^                        't#@@
~(vOk#@@@@@@@@@@@@@@@#kOv(~".                        Ixb@@@@
  ."!-)fuYL0OZO0LYuf)-!".                           +m@@@@@@
        ..'`````'..                                't#@@@@@@
                                                    +m@@@@@@
                                                     Ixb@@@@
                                                       ,u8@@
                                                       ;X@@@
                                                       ,u8@@
                                                       .1k@@
                                        ?0h0?           ;v8@
                                       +#@@@#+       'i|Jb#@
                                        ?0h0?      .ixd@@@@@
                                                  ._J#@@@@@@
                                                  lu*@@@@@@@
                                                  ~U8@@@@@@@
                                   .>/YLY/>.    .'lu*@@@@@@@
                                  ;v#@@@@@#v!-)jvUQZw#@@@@@@
                                  [b@@@@@@@bb%B@@@@@@@@@@@@@
                                  ;v#@@@@@@@@@@@@@@@@@@@@@@@
                                 .I1XbB@@@@@@@@@@@@@@@@@@@@@
                               .;{Uh@@@@@@@@@@@@@@@@@@@@@@@@
                   .>.        `+ndB@@@@@@@@@@@@@@@@@@@@@@@@@
                  t@@@t      "[Uo@@@@@@@@@@@@@@@@@@@@@@@@@@@
                   .>.      "}C%@@@@@@@@@@@@@@@@@@@@@@@@@@@@
                           `?Y*@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
                          .!rb@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
       .,>?{){?>,.   ,xa@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
    '~xq#@@@@@@@#qx+a@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
  .+U#@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
 .}q@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
 >C@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
)art";
  std::string bottomContent = highlight(" ASCII DOODLER WRITTEN IN C++ WITH SHITTY CLI MADE BY LARPER FOR LARPERS ") + "\n" + highlight(" ASCII-DLE Alpha v0.1.4 ") + "\n\n\n" + highlight(" KEYBINDS / CONTROLS ") + "\n\n" + highlight(" SPACE + SCROLL ") + " VALUE CHANGE \n" + highlight(" ^ + SPACE ") + " SOFTNESS\n\n\n" + highlight(" TOOLS ") + "\n\n" + highlight(" 1 ") + " PAINT " + highlight(" 2 ") + " ERASER " + highlight(" 3 ") + " LINE " + highlight(" 4 ") + " RECTANGLE " + highlight(" 5 ") + " LASSO FILL " + "\n\n" + highlight(" CURRENT RAMP ") + " " + defRamp + "\n\n";
  std::string rightContent = "\n\n" + title + '\n' + bottomContent;

  size_t posL = 0, posR = 0;
  std::cout << "\n\n"; // margin go brrr
  while (posL < featuredArt.size() || posR < rightContent.size())
  {
    size_t nextL = featuredArt.find('\n', posL);
    std::string left = (posL < featuredArt.size()) ? featuredArt.substr(posL, nextL - posL) : std::string(60, ' ');
    posL = (nextL == std::string::npos) ? featuredArt.size() : nextL + 1;

    size_t nextR = rightContent.find('\n', posR);
    std::string right = (posR < rightContent.size()) ? rightContent.substr(posR, nextR - posR) : "";
    posR = (nextR == std::string::npos) ? rightContent.size() : nextR + 1;

    std::cout << left << "     " << right << '\n';
  }
  std::cout << "\n\n"; // margin go brrr
}