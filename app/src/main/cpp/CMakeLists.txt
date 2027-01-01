cmake_minimum_required(VERSION 3.22.1)
project(wellroxx_engine LANGUAGES CXX)

add_library(wellroxx_engine SHARED
    jni_bridge.cpp
)

find_library(android-lib android)
find_library(log-lib log)
find_library(glesv3-lib GLESv3)

target_include_directories(wellroxx_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(wellroxx_engine ${android-lib} ${log-lib} ${glesv3-lib})
