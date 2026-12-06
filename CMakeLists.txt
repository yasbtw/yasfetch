cmake_minimum_required(VERSION 3.16)
project(yasfetch C)
set(CMAKE_C_STANDARD 11)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.c")
add_executable(yasfetch
    ${SOURCES}
)
target_include_directories(yasfetch PRIVATE include)




add_custom_command(TARGET yasfetch POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/logo.txt"
         "${CMAKE_SOURCE_DIR}/template.txt"
        "$<TARGET_FILE_DIR:yasfetch>"
)
