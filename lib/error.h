#pragma once

#include <string>

struct Token;

void error(int line, std::string message);
void error(Token &token, std::string message);