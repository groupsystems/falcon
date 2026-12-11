cmake_minimum_required(VERSION 3.16)

project(cpp_http_server VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(httpserver
    src/main.cpp
    src/router.cpp
)

target_include_directories(httpserver PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if (WIN32)
    target_link_libraries(httpserver PRIVATE ws2_32)
endif()
