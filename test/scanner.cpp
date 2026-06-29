#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest.h>
#include "scanner.h"

TEST_CASE("EOF")
{
    Scanner s("");

    auto t = s.scan();

    CHECK(t.type == TokenKind::Eof);
}
