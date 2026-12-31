#include "arcade/fonts.hpp"

#include <cstdlib>
#include <filesystem>

namespace arcade {

std::vector<std::string> fontCandidates() {
    std::vector<std::string> out;
    if (const char* env = std::getenv("ARCADE_FONT"); env && *env) out.emplace_back(env);
    out.insert(out.end(), {
                              "arial.ttf",
                              "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
                              "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf",
                              "/usr/share/fonts/dejavu-sans-fonts/DejaVuSans-Bold.ttf",
                              "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
                              "/usr/share/fonts/truetype/ubuntu/Ubuntu-B.ttf",
                              "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
                              "/Library/Fonts/Arial.ttf",
                              "C:/Windows/Fonts/arialbd.ttf",
                              "C:/Windows/Fonts/arial.ttf",
                          });
    return out;
}

std::optional<std::string> findFont() {
    std::error_code ec;
    for (const auto& path : fontCandidates())
        if (std::filesystem::is_regular_file(path, ec)) return path;
    return std::nullopt;
}

}  // namespace arcade
