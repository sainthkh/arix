#include "scanner.h"

Scanner::Scanner(const char *source)
{
    start = source;
    current = source;
    line = 1;
}

Token Scanner::scan()
{
    skipWhitespace();
    start = current;

    if (isAtEnd())
        return makeToken(TokenKind::Eof);

    char c = advance();
    if (isAlpha(c))
        return identifier();
    if (isDigit(c))
        return number();

    switch (c)
    {
    case '(':
        return makeToken(TokenKind::LeftParen);
    case ')':
        return makeToken(TokenKind::RightParen);
    case '{':
        return makeToken(TokenKind::LeftBrace);
    case '}':
        return makeToken(TokenKind::RightBrace);
    case ';':
        return makeToken(TokenKind::Semicolon);
    case ',':
        return makeToken(TokenKind::Comma);
    case '.':
        return makeToken(TokenKind::Dot);
    case '-':
        return makeToken(TokenKind::Minus);
    case '+':
        return makeToken(TokenKind::Plus);
    case '/':
        return makeToken(TokenKind::Slash);
    case '*':
        return makeToken(TokenKind::Star);
    case '!':
        return makeToken(
            match('=') ? TokenKind::BangEqual : TokenKind::Bang);
    case '=':
        return makeToken(
            match('=') ? TokenKind::EqualEqual : TokenKind::Equal);
    case '<':
        return makeToken(
            match('=') ? TokenKind::LessEqual : TokenKind::Less);
    case '>':
        return makeToken(
            match('=') ? TokenKind::GreaterEqual : TokenKind::Greater);
    case '"':
        return string();
    }

    return errorToken("Unexpected character.");
}

bool Scanner::isAlpha(char c)
{
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           c == '_';
}

bool Scanner::isDigit(char c)
{
    return c >= '0' && c <= '9';
}

bool Scanner::isAtEnd()
{
    return *current == '\0';
}

char Scanner::advance()
{
    current++;
    return current[-1];
}

char Scanner::peek()
{
    return *current;
}

char Scanner::peekNext()
{
    if (isAtEnd())
        return '\0';
    return current[1];
}

bool Scanner::match(char expected)
{
    if (isAtEnd())
        return false;
    if (*current != expected)
        return false;
    current++;
    return true;
}

Token Scanner::makeToken(TokenKind type)
{
    Token token;
    token.type = type;
    token.start = start;
    token.length = (int)(current - start);
    token.line = line;
    return token;
}

Token Scanner::errorToken(const char *message)
{
    Token token;
    token.type = TokenKind::Error;
    token.start = message;
    token.length = (int)strlen(message);
    token.line = line;
    return token;
}

void Scanner::skipWhitespace()
{
    for (;;)
    {
        char c = peek();
        switch (c)
        {
        case ' ':
        case '\r':
        case '\t':
            advance();
            break;
        case '\n':
            line++;
            advance();
            break;
        case '/':
            if (peekNext() == '/')
            {
                // A comment goes until the end of the line.
                while (peek() != '\n' && !isAtEnd())
                    advance();
            }
            else
            {
                return;
            }
            break;
        default:
            return;
        }
    }
}

TokenKind Scanner::checkKeyword(int start, int length,
                                const char *rest, TokenKind type)
{
    if (this->current - this->start == start + length &&
        memcmp(this->start + start, rest, length) == 0)
    {
        return type;
    }

    return TokenKind::Identifier;
}

TokenKind Scanner::identifierType()
{
    switch (start[0])
    {
    case 'a':
        return checkKeyword(1, 2, "nd", TokenKind::And);
    case 'c':
        return checkKeyword(1, 4, "lass", TokenKind::Class);
    case 'e':
        return checkKeyword(1, 3, "lse", TokenKind::Else);
    case 'f':
        if (current - start > 1)
        {
            switch (start[1])
            {
            case 'a':
                return checkKeyword(2, 3, "lse", TokenKind::False);
            case 'o':
                return checkKeyword(2, 1, "r", TokenKind::For);
            case 'u':
                return checkKeyword(2, 1, "n", TokenKind::Fun);
            }
        }
        break;
    case 'i':
        return checkKeyword(1, 1, "f", TokenKind::If);
    case 'n':
        return checkKeyword(1, 2, "il", TokenKind::Nil);
    case 'o':
        return checkKeyword(1, 1, "r", TokenKind::Or);
    case 'p':
        return checkKeyword(1, 4, "rint", TokenKind::Print);
    case 'r':
        return checkKeyword(1, 5, "eturn", TokenKind::Return);
    case 's':
        return checkKeyword(1, 4, "uper", TokenKind::Super);
    case 't':
        if (current - start > 1)
        {
            switch (start[1])
            {
            case 'h':
                return checkKeyword(2, 2, "is", TokenKind::This);
            case 'r':
                return checkKeyword(2, 2, "ue", TokenKind::True);
            }
        }
        break;
    case 'v':
        return checkKeyword(1, 2, "ar", TokenKind::Var);
    case 'w':
        return checkKeyword(1, 4, "hile", TokenKind::While);
    }

    return TokenKind::Identifier;
}

Token Scanner::identifier()
{
    while (isAlpha(peek()) || isDigit(peek()))
        advance();
    return makeToken(identifierType());
}

Token Scanner::number()
{
    while (isDigit(peek()))
        advance();

    if (peek() == '.' && isDigit(peekNext()))
    {
        advance();

        while (isDigit(peek()))
            advance();
    }

    return makeToken(TokenKind::Number);
}

Token Scanner::string()
{
    while (peek() != '"' && !isAtEnd())
    {
        if (peek() == '\n')
            line++;
        advance();
    }

    if (isAtEnd())
        return errorToken("Unterminated string.");

    advance();
    return makeToken(TokenKind::String);
}
