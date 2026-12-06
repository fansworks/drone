cmake_minimum_required(VERSION 3.16)
project(drone_host_tests C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 主机侧只编译平台无关的飞控核心文件。
add_library(drone_core STATIC
    ../components/drone_core/src/drone_protocol.c
    ../components/drone_core/src/drone_controller.c
    ../components/drone_core/src/pid.c
    ../components/drone_core/src/mixer.c
)

target_include_directories(drone_core PUBLIC
    stubs
    ../components/drone_core/include
)

enable_testing()

foreach(name protocol pid mixer)
    add_executable(test_${name} test_${name}.c)
    target_link_libraries(test_${name} PRIVATE drone_core)
    add_test(NAME ${name} COMMAND test_${name})
endforeach()
