/* Author: Kenner Jimenez
*/

// Local Includes
#include "../ProcessData/csvReplay.h"

// System Includes
#include <doctest/doctest.h>

TEST_CASE("parseTimestamp function: just a normal value") {
  auto ms = parseTimestamp("09:30:00.173");
  REQUIRE(ms.has_value());
  CHECK(*ms == 34'200'173);  // (9*3600 + 30*60) * 1000 + 173
}

TEST_CASE("parseTimestamp function: midnight and end of the day") {
  CHECK(parseTimestamp("00:00:00.000") == 0);
  CHECK(parseTimestamp("23:59:59.999") == 86'399'999);
}

