#include "chip.h"

#include <cstdint>
#include <cstring>
#include <iostream>

extern "C" {
#include "lauxlib.h"
#include "lua.h"
#include "lualib.h"
}

#include "filesystem/vfs.h"

namespace Nanotron {
Chip::Chip() {
  lua_state = luaL_newstate();
  luaL_openlibs(lua_state);
  lua_pushlightuserdata(lua_state, this);
  lua_setfield(lua_state, LUA_REGISTRYINDEX, "NanotronChip");
  lua_register(lua_state, "poke", l_poke);
  lua_register(lua_state, "peek", l_peek);
  ram = new uint8_t[MEMORY_SIZE];
  vfs = Filesystem::VFS::LoadFS();
  memset(ram, 0, MEMORY_SIZE);
}

Chip::~Chip() {
  delete[] ram;
  lua_close(lua_state);
}

void Chip::RunProgram(const std::string &script) {
  lua_State *co = lua_newthread(lua_state);
  std::string wrapped = script + R"(

if _init then
  _init()
end

function __nanotron_wrap_update()
	while _update do
		local ok, err = pcall(_update)
		if not ok then
			print(err)
			break
		end
		coroutine.yield()
	end
end

__nanotron_wrap_update()
  )";

  if (luaL_loadstring(co, wrapped.c_str()) != LUA_OK) {
    std::cerr << lua_tostring(co, -1) << std::endl;
  }

  int nres = 0;
  int status = lua_resume(co, nullptr, 0, &nres);
  if (status == LUA_YIELD) {
    lua_pushvalue(co, -1);
    int ref = luaL_ref(co, LUA_REGISTRYINDEX);
    threads.push_back(Chip::ScriptThread{co, ref});
  } else if (status != LUA_OK) {
    std::cerr << lua_tostring(co, -1) << std::endl;
  }
}

void Chip::Update() {
  for (auto it = threads.begin(); it != threads.end();) {
    int nres = 0;
    int status = lua_resume(it->co, nullptr, 0, &nres);

    if (status == LUA_OK) {
      threads.erase(it);
      luaL_unref(it->co, LUA_REGISTRYINDEX, it->ref);
    } else if (status == LUA_YIELD) {
      it++;
    } else {
      threads.erase(it);
      luaL_unref(it->co, LUA_REGISTRYINDEX, it->ref);
      std::cerr << lua_tostring(it->co, -1) << std::endl;
    }
  }
}

void Chip::Poke(int idx, uint8_t value) { ram[idx] = value; }

uint8_t Chip::Peek(int idx) { return ram[idx]; }

const uint8_t &Chip::GetRAM() { return *ram; }

Chip *Chip::GetChipFromState(lua_State *L) {
  lua_getfield(L, LUA_REGISTRYINDEX, "NanotronChip");
  Chip *chip = (Chip *)lua_touserdata(L, -1);
  lua_pop(L, 1);
  return chip;
}

int Chip::l_poke(lua_State *L) {
  Chip *chip = GetChipFromState(L);
  int n = lua_gettop(L);
  if (n >= 2) {
    int addr = (int)luaL_checkinteger(L, 1);
    uint8_t value = (uint8_t)luaL_checkinteger(L, 2);
    chip->Poke(addr, value);
    return 0;
  }
  return luaL_error(L, "usage: poke(addr, value)");
}

int Chip::l_peek(lua_State *L) {
  Chip *chip = GetChipFromState(L);
  int n = lua_gettop(L);
  if (n >= 1) {
    int addr = (int)luaL_checkinteger(L, 1);
    lua_pushinteger(L, chip->Peek(addr));
    return 1;
  }
  return luaL_error(L, "usage: peek(addr)");
}
} // namespace Nanotron
