cmake_minimum_required(VERSION 3.20)
project(aoc C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -Wpedantic)
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif()

file(GLOB COMMON_SRC CONFIGURE_DEPENDS common/*.c)
add_library(aoc_common STATIC ${COMMON_SRC})
target_include_directories(aoc_common PUBLIC common thirdparty)

enable_testing()

file(GLOB DAY_DIRS LIST_DIRECTORIES true CONFIGURE_DEPENDS
        ${CMAKE_SOURCE_DIR}/20*/day*)

foreach (dir IN LISTS DAY_DIRS)
    if (NOT EXISTS ${dir}/solution.c)
        continue()
    endif ()

    get_filename_component(day ${dir} NAME)
    get_filename_component(year_dir ${dir} DIRECTORY)
    get_filename_component(year ${year_dir} NAME)
    set(name ${year}_${day})

    add_executable(${name} runner/main.c ${dir}/solution.c)
    target_link_libraries(${name} PRIVATE aoc_common)
    target_compile_definitions(${name} PRIVATE
            AOC_INPUT_PATH="${dir}/input.txt")

    if (EXISTS ${dir}/test.c)
        add_executable(${name}_test ${dir}/test.c ${dir}/solution.c)
        target_link_libraries(${name}_test PRIVATE aoc_common)
        add_test(NAME ${name} COMMAND ${name}_test)
    endif ()
endforeach ()
