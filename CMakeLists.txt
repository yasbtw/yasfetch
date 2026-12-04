cmake_minimum_required(VERSION 3.16)
project(yasfetch C)
set(CMAKE_C_STANDARD 11)


add_executable(yasfetch
    src/main.c
    src/logo.c
)

add_custom_command(TARGET yasfetch POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/logo.txt"
        "$<TARGET_FILE_DIR:yasfetch>/logo.txt"
)
