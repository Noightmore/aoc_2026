cmake_minimum_required(VERSION 4.0)
project(aoc_2026 C CXX ASM_NASM)

set(CMAKE_CXX_STANDARD 26)

add_subdirectory(src/aoc2026lib)

enable_language(ASM_NASM)
set(NASM_COMPILER nasm)
set(CXXFLAGS -O3 -march=native -Wall -Werror -Wpedantic -mtune=native -fno-exceptions -mmmx -fno-rtti -fomit-frame-pointer -fno-stack-ch)
set(CMAKE_ASM_NASM_OBJECT_FORMAT elf64)
set(CMAKE_ASM_NASM_COMPILE_OBJECT "<CMAKE_ASM_NASM_COMPILER> <INCLUDES> <FLAGS> -f ${CMAKE_ASM_NASM_OBJECT_FORMAT}  -o <OBJECT> <SOURCE>")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -no-pie")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-z,stack-size=268435456")

set(SOURCE_FILES src/main.cpp)

add_executable(aoc_2026 ${SOURCE_FILES})
target_link_libraries(aoc_2026 PRIVATE aoc2026lib)
