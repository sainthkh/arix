#include "error.h"

#include <iostream>
#include <format>

#include "token.h"

void report(int line, std::string_view where, std::string_view message);

void error(int line, std::string message)
{
    report(line, "", message);
}

void error(Token &token, std::string message)
{
    if (token.type == TokenKind::Eof)
    {
        report(token.line, " at end", message);
    }
    else
    {
        auto where = std::format(" at '{}'", token.start);
        report(token.line, where, message);
    }
}

void report(int line, std::string_view where, std::string_view message)
{
    auto err = std::format("[line {}] Error {}: {}", line, where, message);
    std::cout << err;
}