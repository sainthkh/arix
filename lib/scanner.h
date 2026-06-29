#pragma once

#include "token.h"

class Scanner
{
public:
    Scanner(const char *source);
    Token scan();

private:
    const char *start;
    const char *current;
    int line;

    bool isAlpha(char c);
    bool isDigit(char c);
    bool isAtEnd();
    char advance();
    char peek();
    char peekNext();
    bool match(char expected);
    Token makeToken(TokenKind type);
    Token errorToken(const char *message);
    void skipWhitespace();
    TokenKind checkKeyword(int start, int length,
                           const char *rest, TokenKind type);
    TokenKind identifierType();
    Token identifier();
    Token number();
    Token string();
};