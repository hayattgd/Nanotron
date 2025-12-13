file(GLOB LUA_SRC "thirdparty/lua/*.c")

list(REMOVE_ITEM LUA_SRC "thirdparty/lua/src/lua.c" "thirdparty/lua/src/luac.c")

add_library(lua STATIC ${LUA_SRC})
target_include_directories(lua PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
