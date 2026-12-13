
cmake_minimum_required(VERSION 3.20)

project(CustomProcessInjector LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Injector
    src/main.cpp
    src/process/ProcessManager.cpp
    src/memory/MemoryInspector.cpp
    src/memory/MemoryRegion.cpp
    src/cli/menu.cpp
)

add_library(Payload SHARED
    src/payload_dll/Payload.cpp
)

set_target_properties(Injector Payload PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>"
)

target_include_directories(Injector PRIVATE
    src
)

if(MSVC)
    target_compile_options(Injector PRIVATE /W4 /EHsc)
    target_compile_options(Payload PRIVATE /W4 /EHsc)
endif()
