/* Author: Kenner Jimenez
 *
 */

#include "WireProtocol.h"
#include <doctest/doctest.h>

TEST_CASE("Correct packing for header")
{
  CHECK(sizeof(FrameHeader) == 4);
}
TEST_CASE("Correct packing for heartbeat")
{
  CHECK(sizeof(Heartbeat) == 8);
}
TEST_CASE("Correct packing for session control message")
{
  CHECK(sizeof(SessionControl) == 9);
}