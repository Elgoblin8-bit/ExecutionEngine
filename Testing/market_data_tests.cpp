/* Author: Kenner Jimenez
 *
 */
#include "WireProtocol.h"
#include <doctest/doctest.h>

TEST_CASE("Correct packing for quotebody")
{
  CHECK(sizeof(QuoteBody) == 44);
}