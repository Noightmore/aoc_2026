set(CMAKE_CXX_STANDARD 26)

set(SOURCES days.hpp day1/day1.c
        vector_h.hpp
        dict_h.hpp
        day2/day2.c
        day3/day3.c)

add_library(aoc2026lib STATIC ${SOURCES})

target_include_directories(aoc2026lib PUBLIC .)
set_target_properties(aoc2026lib PROPERTIES VERSION 1.0 SOVERSION 1 LINKER_LANGUAGE CXX)