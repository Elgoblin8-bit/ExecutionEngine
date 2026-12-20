/* Author: Kenner Jimenez
*/
#ifndef EXECUTIONENGINE_CSVREPLAY_H
#define EXECUTIONENGINE_CSVREPLAY_H
// Macros
#pragma once

// System Includes
#include <cstdint>
#include <istream>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

inline constexpr std::int64_t kPriceScale = 10'000;

// "09:30:00.173" -> milliseconds since midnight.
std::optional<std::int64_t> parseTimestamp(std::string_view text);

// "34.19" -> 341900
std::optional<std::int64_t> parsePriceFixed(std::string_view text);

// find each delimiter (,) and collect the fields , including empty ones.
std::vector<std::string_view> splitFields(std::string_view line);

// True if the line is a comment (#), blank, or the header row.
bool isSkippableLine(std::string_view line);

#endif // EXECUTIONENGINE_CSVREPLAY_H
