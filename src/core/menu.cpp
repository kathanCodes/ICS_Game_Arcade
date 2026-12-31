#include "arcade/menu.hpp"

#include <sstream>

namespace arcade {

std::optional<int> parseMenuChoice(const std::string& line) {
    std::istringstream in(line);
    int choice = 0;
    if (!(in >> choice)) return std::nullopt;
    std::string rest;
    if (in >> rest) return std::nullopt;  // trailing junk such as "1x"
    if (choice < 1 || choice > 4) return std::nullopt;
    return choice;
}

}  // namespace arcade
