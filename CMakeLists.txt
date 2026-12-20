cmake_minimum_required(VERSION 3.20)

project(RedisClone LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(redis_clone src/main.cpp src/kv_store.cpp src/commands.cpp)
target_compile_options(redis_clone PRIVATE -Wall -Werror -Wextra -Wpedantic -Wconversion -Wsign-conversion)