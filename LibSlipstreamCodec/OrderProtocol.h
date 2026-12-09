/* Author: Kenner Jimenez
 * Description: The protocol used for the bidirectional connection between the
 * slipstream and Order Entry Client.
 */
#ifndef EXECUTIONENGINE_ORDERPROTOCOL_H
#define EXECUTIONENGINE_ORDERPROTOCOL_H

// Macros
#pragma once
#pragma pack(push, 1)

// System includes
#include <cstdint>

// msg_type for new orders = 10
struct NewOrder
{
  uint64_t client_order_id;
  char symbol[12];
  char status;
  uint64_t ts_ns;
  int64_t trade_id;
  char side;
  uint32_t qty;
  int64_t limit_px;
};
// msg_type for exec reports = 11
struct ExecReport
{
  uint64_t client_order_id;
  uint64_t ts_ns;
  uint8_t status;
  uint32_t filled_qty;
  int64_t avg_px;
  uint8_t reason_code;
};

static_assert(sizeof(NewOrder) == 50, "New Order size is not correct");
static_assert(sizeof(ExecReport) == 30, "Exec Report size is not correct");

#pragma pack(pop)
#endif // EXECUTIONENGINE_ORDERPROTOCOL_H