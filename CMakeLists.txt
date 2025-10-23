cmake_minimum_required(VERSION 3.15 FATAL_ERROR)
project(rzlib)

#set(CMAKE_SH "CMAKE_SH-NOTFOUND" CACHE INTERNAL "" FORCE)

#set(CMAKE_INCLUDE_CURRENT_DIR ON)

# generate compile_commands.json file
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 设置Debug构建类型
set(CMAKE_BUILD_TYPE Debug)

# 设置Release构建类型
# set(CMAKE_BUILD_TYPE Release)

message("====================set env.cmake=========================")
message(STATUS "PROJECT_BINARY_DIR = " ${PROJECT_BINARY_DIR})
message(STATUS "PROJECT_SOURCE_DIR = " ${PROJECT_SOURCE_DIR})
message(STATUS "CMAKE_SOURCE_DIR = " ${CMAKE_SOURCE_DIR})
message(STATUS "CMAKE_BUILD_TYPE = ${CMAKE_BUILD_TYPE}")
set(PROJECT_LIBRARY_DIR ${PROJECT_SOURCE_DIR}/libs)
set(PROJECT_LIBRARY_INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include)
set(PROJECT_LIBRARY_SO_DIR ${PROJECT_LIBRARY_DIR}/so)
set(PROJECT_LIBRARY_A_DIR ${PROJECT_LIBRARY_DIR}/a)
message(STATUS "PROJECT_LIBRARY_DIR = ${PROJECT_LIBRARY_DIR}")
message(STATUS "PROJECT_LIBRARY_INCLUDE_DIR = ${PROJECT_LIBRARY_INCLUDE_DIR}")
message(STATUS "PROJECT_LIBRARY_SO_DIR = ${PROJECT_LIBRARY_SO_DIR}")
message(STATUS "PROJECT_LIBRARY_A_DIR = ${PROJECT_LIBRARY_A_DIR}")

# 设置静态库文件目录
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_LIBRARY_A_DIR})
# 动态库文件目录
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_LIBRARY_SO_DIR})
# 可执行文件目录
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
# 设置Debug版本的输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}/bin/debug)
# 设置Release版本的输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}/bin/release)

include_directories(
    src
    src/container
    src/protocol
    src/interface
)

#add link library，添加可执行文件所需要的库，比如我们用到了libm.so（命名规则：lib+name+.so），就添加该库的名称
link_directories(
    ${PROJECT_LIBRARY_SO_DIR}
    ${PROJECT_LIBRARY_A_DIR}
)
add_subdirectory(src)
add_subdirectory(test)

#enable_testing()
#add_test(NAME zrtest_one COMMAND test_one)
#add_test(NAME zrtest_two COMMAND test_two)
