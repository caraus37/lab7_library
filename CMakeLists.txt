
cmake_minimum_required(VERSION 3.20)

project(lab7_library LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(lab7_library
        src/main.c
        src/car.c
        src/inventory.c
        src/storage.c
        src/menu.c
)

target_include_directories(lab7_library PRIVATE include)
