cmake_minimum_required(VERSION 3.15)
project(OlympicsDS CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optionally allow users to point to the course includes (wet1util.h)
set(COURSE_INCLUDE_DIR "" CACHE PATH "Path to directory containing wet1util.h")
if(COURSE_INCLUDE_DIR)
  include_directories(${COURSE_INCLUDE_DIR})
endif()

add_executable(olympics
  main.cpp
  Olympicsa1.cpp
  Team.cpp
)

target_include_directories(olympics PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})


