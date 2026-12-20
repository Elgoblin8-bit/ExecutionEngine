/* Author: Kenner Jimenez
*/

// Local Includes
#include "../ProcessData/csvReplay.h"

// System Includes
#include <doctest/doctest.h>

TEST_CASE("Parsing a timestamp")
{
  SUBCASE("just a normal value") {
    auto ms = parseTimestamp("09:30:00.173");
    REQUIRE(ms.has_value());
    // (9*3600 + 30*60) * 1000 + 173
    CHECK(*ms == 34'200'173);
  }

  SUBCASE("midnight and end of the day") {
    CHECK(parseTimestamp("00:00:00.000") == 0);
    CHECK(parseTimestamp("23:59:59.999") == 86'399'999);
  }

  SUBCASE("bad inputs are rejected")
  {
    CHECK_FALSE(parseTimestamp("").has_value());
    CHECK_FALSE(parseTimestamp("09:30:00").has_value());
    CHECK_FALSE(parseTimestamp("09:30:00.17a").has_value());
    CHECK_FALSE(parseTimestamp("24:00:00.000").has_value());

  }
}

TEST_CASE("Parsing prices to fixed point numbers")
{
  SUBCASE("normal value")
  {
    CHECK(parsePriceFixed("34.19") == 341'900);
    CHECK(parsePriceFixed("101.25") == 1'012'500);
  }
  SUBCASE("reject bad inputs")
  {
    CHECK_FALSE(parsePriceFixed("").has_value());
    CHECK_FALSE(parsePriceFixed("abc").has_value());
    CHECK_FALSE(parsePriceFixed("34.").has_value());
    CHECK_FALSE(parsePriceFixed("34.1.2").has_value());
    CHECK_FALSE(parsePriceFixed("34.12345").has_value());
  }

}

