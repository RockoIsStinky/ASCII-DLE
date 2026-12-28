#pragma once
#include <string>
#include <sstream>
int getWidth(const std::string &str);

void centerAlign(std::string &str, int w);
void wrap(std::string &str, int w);
std::string highlight(const std::string &str);