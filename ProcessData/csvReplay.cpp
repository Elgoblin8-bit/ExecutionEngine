/* Author: Kenner Jimenez
 */

// Local Includes
#include "csvReplay.h"

// System Includes
#include <charconv>

bool
isDigit(char c)
{
  return c >= '0' && c <= '9';
}

std::optional<std::int64_t>
parseDigits(std::string_view text)
{
  if (text.empty()) {
    return std::nullopt;
  }
  for (char c : text) {
    if (!isDigit(c)) {
      return std::nullopt;
    }
  }

  std::int64_t value{};
  auto [ptr, ec] =
    std::from_chars(text.data(), text.data() + text.size(), value);
  if (ec != std::errc{} || ptr != text.data() + text.size()) {
    return std::nullopt;
  }
  return value;
}

// Format ["HH:MM:SS.mmm"]
std::optional<std::int64_t>
parseTimestamp(std::string_view text)
{
  if (text.size() != 12) {
    return std::nullopt;
  }
  if (text[2] != ':' || text[5] != ':' || text[8] != '.') {
    return std::nullopt;
  }

  auto hh = parseDigits(text.substr(0, 2));
  auto mm = parseDigits(text.substr(3, 2));
  auto ss = parseDigits(text.substr(6, 2));
  auto ms = parseDigits(text.substr(9, 3));
  if (!hh || !mm || !ss || !ms) {
    return std::nullopt;
  }

  if (*hh > 23 || *mm > 59 || *ss > 59) {
    return std::nullopt;
  }

  return ((*hh * 60 + *mm) * 60 + *ss) * 1000 + *ms;
}

// Ex: 34.19 -> 341900  [Fixed point x10,000]
std::optional<std::int64_t>
parsePriceFixed(std::string_view text)
{
  std::string_view wholePart{ text };
  std::string_view fractional{};
  bool hasPoint{};
  auto point{ text.find('.') };
  if (point != std::string_view::npos) {
    hasPoint = true;
    wholePart = text.substr(0, point);
    fractional = text.substr(point + 1);
  }

  auto whole{ parseDigits(wholePart) };
  if (!whole) {
    return std::nullopt;
  }

  std::int64_t frac{};
  if (hasPoint) {
    if (fractional.empty() || fractional.size() > 4) {
      return std::nullopt;
    }
    auto fracPart{ parseDigits(fractional) };
    if (!fracPart) {
      return std::nullopt;
    }
    frac = *fracPart;
    for (std::size_t i{ fractional.size() }; i < 4; ++i) {
      // 19 -> 190 -> 1900
      frac *= 10;
    }
  }
  std::int64_t res{ *whole * 10000 + frac };
  return res;
}

std::vector<std::string_view>
splitFields(std::string_view line)
{
  std::vector<std::string_view> fields;
  fields.reserve(10);

  std::size_t startPoint{};
  while (true) {
    std::size_t commaPosition{ line.find(',', startPoint) };
    // End of line
    if (commaPosition == std::string_view::npos) {
      fields.push_back(line.substr(startPoint));
      break;
    }
    fields.push_back(line.substr(startPoint, commaPosition - startPoint));
    startPoint = commaPosition + 1;
  }
  return fields;
}

bool
isBlank(std::string_view line)
{
  for (char c : line) {
    if (c != ' ' && c != '\t' && c != '\r' && c != '\n')
      return false;
  }
  return true;
}

bool
isSkippableLine(std::string_view line)
{
  if (isBlank(line)) {
    return true;
  }
  if (line.front() == '#') {
    return true;
  }
  if (line.substr(0, 9) == "Timestamp") {
    return true;
  }
  return false;
}
