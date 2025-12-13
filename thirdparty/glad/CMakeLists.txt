cmake_minimum_required(VERSION 3.16)

add_library(glad src/gles2.c)
target_include_directories(glad PUBLIC include)
