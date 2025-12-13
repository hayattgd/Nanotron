file(GLOB LUA_SRC "thirdparty/lua/*.c")

list(
  REMOVE_ITEM LUA_SRC
  "${CMAKE_SOURCE_DIR}/thirdparty/lua/lua.c"
  "${CMAKE_SOURCE_DIR}/thirdparty/lua/luac.c"
  "${CMAKE_SOURCE_DIR}/thirdparty/lua/onelua.c"
)

add_library(lua STATIC ${LUA_SRC})
target_include_directories(lua PUBLIC "thirdparty/lua")
