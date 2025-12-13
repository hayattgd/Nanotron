#include "chip.h"

#include <cstdint>
#include <cstring>

#include "filesystem/vfs.h"

namespace Nanotron {
Chip::Chip() {
  ram = new uint8_t[MEMORY_SIZE];
  vfs = Filesystem::VFS::LoadFS();
  memset(ram, 0, MEMORY_SIZE);
}

Chip::~Chip() { delete[] ram; }

void Chip::Poke(int idx, uint8_t value) { ram[idx] = value; }

uint8_t Chip::Peek(int idx) { return ram[idx]; }

const uint8_t &Chip::GetRAM() { return *ram; }
} // namespace Nanotron
