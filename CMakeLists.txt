cmake_minimum_required(VERSION 3.30)

project(
        factory
        VERSION 0.1.0
        DESCRIPTION "A library that provide a factory using c++26 reflection"
        LANGUAGES CXX
)

include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)

FetchContent_Declare(
        reflutils
        GIT_REPOSITORY https://github.com/BenoitRoux0/libreflutils.git
        GIT_TAG main
)

FetchContent_MakeAvailable(googletest)
FetchContent_MakeAvailable(reflutils)

add_library(factory INTERFACE)
add_library(factory::factory ALIAS factory)

target_link_libraries(
        factory
        INTERFACE reflutils::reflutils
)

set (CMAKE_CXX_STANDARD 26)
add_compile_options(-freflection)

target_include_directories(factory INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

add_executable(
        demo
        demo/main.cpp
)

target_link_libraries(
        demo
        factory::factory
)
