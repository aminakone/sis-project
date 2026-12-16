cmake_minimum_required(VERSION 3.16)
project(sis CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

add_library(sis_core src/validation.cpp src/logger.cpp)
target_include_directories(sis_core PUBLIC include)

add_executable(sis src/main.cpp src/database.cpp)
target_include_directories(sis PRIVATE include ${PQXX_INCLUDE_DIRS})
target_link_libraries(sis PRIVATE sis_core ${PQXX_LIBRARIES})
