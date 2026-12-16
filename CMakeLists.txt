cmake_minimum_required(VERSION 3.25)

project(dgl-application
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_OBJCXX_STANDARD 20)
set(CMAKE_OBJCXX_STANDARD_REQUIRED ON)
set(CMAKE_OBJCXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_COLOR_DIAGNOSTICS ON)

add_subdirectory(dpf)

dpf__add_dgl_opengl3(FALSE, FALSE, FALSE)

add_executable(dgl-application
    main.cpp)

target_link_libraries(dgl-application PRIVATE dgl-opengl3)