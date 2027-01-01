#pragma once

#include <optional>
#include <string>
#include <vector>

namespace arcade {

/// Font files to try, in order: $ARCADE_FONT, the original "arial.ttf" in the working
/// directory, then common system fonts on Linux, macOS and Windows.
std::vector<std::string> fontCandidates();
/// The first candidate that exists, if any.
std::optional<std::string> findFont();

}  // namespace arcade
