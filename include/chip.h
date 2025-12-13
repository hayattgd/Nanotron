#pragma once

#include <cstdint>

extern "C" {
#include "lua.h"
}

#include "filesystem/vfs.h"

namespace Nanotron {
class Chip {
public:
  static constexpr int PALETTE_COLORS = 64;

  static constexpr int SCREEN_WIDTH = 320;
  static constexpr int SCREEN_HEIGHT = 180;

  static constexpr int MEMORY_SIZE = 0xffff;
  static constexpr int PALETTE_SIZE = PALETTE_COLORS * 3;
  static constexpr int PALETTE_ADDR = 0;
  static constexpr int VRAM_SIZE = SCREEN_WIDTH * SCREEN_HEIGHT;
  static constexpr int VRAM_ADDR = PALETTE_SIZE + 1;
  Chip();
  ~Chip();
  void RunProgram(const std::string &script);
  void Update();
  void Poke(int idx, uint8_t value);
  uint8_t Peek(int idx);
  const uint8_t &GetRAM();
  Filesystem::VFS *vfs;

private:
  struct ScriptThread {
    lua_State *co;
    int ref;
    bool started;
  };
  lua_State *lua_state;
  std::vector<ScriptThread> threads;
  uint8_t *ram;

  static Chip *GetChipFromState(lua_State *L);
  static int l_poke(lua_State *L);
  static int l_peek(lua_State *L);
};
} // namespace Nanotron
