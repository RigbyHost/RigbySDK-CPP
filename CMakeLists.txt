cmake_minimum_required(VERSION 3.16)
project(rigbysdk_cpp VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CURL REQUIRED)

add_library(rigbysdk STATIC src/rigbysdk.cpp)
target_include_directories(rigbysdk PUBLIC include)
target_link_libraries(rigbysdk PUBLIC CURL::libcurl)
