cmake_minimum_required(VERSION 3.25)
project(one360 C)

add_executable(one360 src/main.c)
set_target_properties(one360 PROPERTIES
    C_STANDARD 17
    C_EXTENSIONS ON
    OUTPUT_NAME "one360"
)
target_compile_options(one360 PRIVATE -Wall -Wextra -Werror)
xsdk_add_xex(one360)
