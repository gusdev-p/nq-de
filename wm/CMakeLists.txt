cmake_minimum_required(VERSION 3.20)

project(nq-wm LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(X11 REQUIRED)

add_executable(nq-wm
    src/main.cpp
)

target_include_directories(nq-wm PRIVATE
    ${X11_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(nq-wm PRIVATE
    ${X11_LIBRARIES}
)