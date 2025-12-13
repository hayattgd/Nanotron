#include "file.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace Nanotron {
std::string LoadTextFile(const std::string &path) {
  std::ifstream file(path);
  if (!file.is_open()) {
    throw std::runtime_error("Failed to open file: " + path);
  }

  std::stringstream buffer;
  buffer << file.rdbuf();
  return buffer.str();
}
} // namespace Nanotron
