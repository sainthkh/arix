#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest.h>
#include "scanner.h"

#define SKIP_TOKENS(n)            \
    for (int i = 0; i < (n); i++) \
        s.scan();

TEST_CASE("EOF")
{
    Scanner s("");
    auto t = s.scan();

    CHECK(t.type == TokenKind::Eof);
}

TEST_CASE("Parentheses")
{
    Scanner s("f()");
    SKIP_TOKENS(1);
    auto t = s.scan();
    auto t2 = s.scan();

    CHECK(t.type == TokenKind::LeftParen);
    CHECK(t2.type == TokenKind::RightParen);
}

TEST_CASE("Braces")
{
    Scanner s("if (x) {}");
    SKIP_TOKENS(4);
    auto t = s.scan();
    auto t2 = s.scan();

    CHECK(t.type == TokenKind::LeftBrace);
    CHECK(t2.type == TokenKind::RightBrace);
}

TEST_CASE("Semicolon")
{
    Scanner s("a = 4;");
    SKIP_TOKENS(3);
    auto t = s.scan();

    CHECK(t.type == TokenKind::Semicolon);
}

TEST_CASE("Dot")
{
    Scanner s("b.x = 3.14");
    SKIP_TOKENS(1);
    auto t = s.scan();

    CHECK(t.type == TokenKind::Dot);
}

TEST_CASE("Comma")
{
    Scanner s("f(a, b);");
    SKIP_TOKENS(3);
    auto t = s.scan();

    CHECK(t.type == TokenKind::Comma);
}

TEST_CASE("Equal")
{
    Scanner s("v = 42");
    SKIP_TOKENS(1);

    auto t = s.scan();

    CHECK(t.type == TokenKind::Equal);
}

TEST_CASE("Arithmetic +-*/")
{
    Scanner s("1 + 2 - 3 * 4 / 5");
    SKIP_TOKENS(1);
    auto t1 = s.scan();
    SKIP_TOKENS(1);
    auto t2 = s.scan();
    SKIP_TOKENS(1);
    auto t3 = s.scan();
    SKIP_TOKENS(1);
    auto t4 = s.scan();

    CHECK(t1.type == TokenKind::Plus);
    CHECK(t2.type == TokenKind::Minus);
    CHECK(t3.type == TokenKind::Star);
    CHECK(t4.type == TokenKind::Slash);
}

TEST_CASE("Comparison")
{
    SUBCASE("!=")
    {
        Scanner s("a != 6");
        SKIP_TOKENS(1);
        auto t = s.scan();

        CHECK(t.type == TokenKind::BangEqual);
    }

    SUBCASE("==")
    {
        Scanner s("b == c");
        SKIP_TOKENS(1);
        auto t = s.scan();

        CHECK(t.type == TokenKind::EqualEqual);
    }

    SUBCASE("<")
    {
        Scanner s("c < 111");
        SKIP_TOKENS(1);
        auto t = s.scan();

        CHECK(t.type == TokenKind::Less);
    }

    SUBCASE("<=")
    {
        Scanner s("d <= 2.11");
        SKIP_TOKENS(1);
        auto t = s.scan();

        CHECK(t.type == TokenKind::LessEqual);
    }

    SUBCASE(">")
    {
        Scanner s("e > 1121");
        SKIP_TOKENS(1);
        auto t = s.scan();

        CHECK(t.type == TokenKind::Greater);
    }

    SUBCASE(">=")
    {
        Scanner s("f >= 337");
        SKIP_TOKENS(1);
        auto t = s.scan();

        CHECK(t.type == TokenKind::GreaterEqual);
    }
}

TEST_CASE("Comment is ignored")
{
    Scanner s("// Comment \n");
    auto t = s.scan();

    CHECK(t.type == TokenKind::Eof);
}
