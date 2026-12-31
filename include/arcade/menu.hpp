#pragma once

#include <optional>
#include <string>

namespace arcade {

/// Parses one line of menu input: an integer 1-4 surrounded by optional whitespace.
/// Anything else (letters, empty lines, out-of-range numbers) gives std::nullopt.
std::optional<int> parseMenuChoice(const std::string& line);

}  // namespace arcade
