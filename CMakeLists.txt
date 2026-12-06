# ESP-IDF 顶层工程入口。
# 本文件只声明工程名与 CMake 最低版本，具体组件由 IDF 自动扫描 components/ 与 main/。
cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

project(pydrone)
