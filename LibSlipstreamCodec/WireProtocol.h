/* Author: Kenner Jimenez
 */
#ifndef EXECUTIONENGINE_WIREPROTOCOL_H
#define EXECUTIONENGINE_WIREPROTOCOL_H

// Macros
#pragma once
#pragma pack(push, 1)

// System includes
#include <cstdint>

// Shared protocols between OECLient and MDCLient
struct FrameHeader
{
  uint16_t body_len;
  uint8_t msg_type;
  uint8_t version;
};
struct Heartbeat
{
  uint64_t ts_ns;
};
struct SessionControl
{
  uint64_t ts_ns;
  uint8_t state;
};

// These are only used in contact with the MDClient
struct QuoteBody
{
  char symbol[12];
  uint64_t ts_ns;
  uint32_t bid_qty;
  uint64_t bid_px;
  uint32_t ask_qty;
  uint64_t ask_px;
};

struct QuoteMessage
{
  FrameHeader header;
  QuoteBody body;
};

// These are only used in contact with the OEClient
struct TradeBody
{
  char symbol[12];
  uint64_t ts_ns;
  uint32_t qty;
  uint64_t px;
  char aggressor;
  uint64_t id;
};

struct TradeMessage
{
  FrameHeader header;
  TradeBody body;
};

static_assert(sizeof(FrameHeader) == 4, "Frame header size is not correct");
static_assert(sizeof(Heartbeat) == 8, "Heartbeat size is not correct");
static_assert(sizeof(SessionControl) == 9,
              "SessionControl size is not correct");
static_assert(sizeof(QuoteBody) == 44, "Quote body size is not correct");
static_assert(sizeof(TradeBody) == 41, "Trade body size is not correct");

#pragma pack(pop)
#endif // EXECUTIONENGINE_WIREPROTOCOL_H
