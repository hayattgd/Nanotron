#include "file.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

namespace Nanotron {
std::string LoadTextFile(const std::string &path) {
  std::ifstream file(path);
  if (!file.is_open()) {
    return "";
  }

  std::stringstream buffer;
  buffer << file.rdbuf();
  return buffer.str();
}
void EnsureDir(const std::filesystem::path &path) {
  if (!std::filesystem::exists(path)) {
    std::filesystem::create_directories(path);
  }
}
} // namespace Nanotron
