/* Author: Kenner Jimenez
 */
#include "OrderProtocol.h"
#include "WireProtocol.h"
#include <doctest/doctest.h>

TEST_CASE("Correct packing for trade body")
{
  CHECK(sizeof(TradeBody) == 41);
}
TEST_CASE("Correct packing for new order")
{
  CHECK(sizeof(NewOrder) == 50);
}
TEST_CASE("Correct packing for exec report")
{
  CHECK(sizeof(ExecReport) == 30);
}