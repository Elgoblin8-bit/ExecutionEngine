/* Author: Kenner Jimenez
 *
 */

// Local
#include "WireProtocol.h"
#include "../ProcessData/csvReplay.h"

// System Includes
#include <doctest/doctest.h>

TEST_CASE("Correct packing for quotebody")
{
  CHECK(sizeof(QuoteBody) == 44);
}