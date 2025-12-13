#pragma once

#include <filesystem>
#include <string>

namespace Nanotron {
std::string LoadTextFile(const std::string &path);
void EnsureDir(const std::filesystem::path &path);
} // namespace Nanotron
