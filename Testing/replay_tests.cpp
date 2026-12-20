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

TEST_CASE("Splitting line into vector of fields")
{
  SUBCASE("normal case")
  {
    auto f = splitFields("a,b,c");
    REQUIRE(f.size() == 3);
    CHECK(f[0] == "a");
    CHECK(f[1] == "b");
    CHECK(f[2] == "c");
  }
  SUBCASE("keep empty fields")
  {
    auto f = splitFields("a,,c");
    REQUIRE(f.size() == 3);
    CHECK(f[1].empty());
  }
  SUBCASE("Parsing a quote row")
  {
    auto f = splitFields("09:30:00.173,Q,SYNTH4,34.18,900,34.19,1100,,,");
    REQUIRE(f.size() == 10);
    CHECK(f[0] == "09:30:00.173");
    CHECK(f[1] == "Q");
    CHECK(f[2] == "SYNTH4");
    CHECK(f[3] == "34.18");
    CHECK(f[4] == "900");
    CHECK(f[5] == "34.19");
    CHECK(f[6] == "1100");
    CHECK(f[7].empty());
    CHECK(f[8].empty());
    CHECK(f[9].empty());
  }
  SUBCASE("Parsing a trade row")
  {
    auto f = splitFields("09:30:00.190,T,SYNTH2,,,,,248.53,65,B");
    REQUIRE(f.size() == 10);
    CHECK(f[0] == "09:30:00.190");
    CHECK(f[1] == "T");
    CHECK(f[2] == "SYNTH2");
    CHECK(f[3].empty());
    CHECK(f[7] == "248.53");
    CHECK(f[8] == "65");
    CHECK(f[9] == "B");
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
