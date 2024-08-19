# 最小 cmake 版本
cmake_minimum_required(VERSION 3.16.3)

# 项目名称
set(PROJECT_NAME StreamingMediaTechLearning)
project(${PROJECT_NAME})
message(STATUS "this is ${PROJECT_NAME} module")

# 设定编译参数
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-deprecated-declarations -std=c++11")
MESSAGE(STATUS "CMAKE_SYSTEM is ${CMAKE_SYSTEM}")
message(STATUS "CMAKE_SYSTEM_NAME:${CMAKE_SYSTEM_NAME}")
message(STATUS "CMAKE_BUILD_TYPE: ${CMAKE_BUILD_TYPE}")
message(STATUS "CMAKE_C_FLAGS: ${CMAKE_C_FLAGS}")
message(STATUS "CMAKE_CXX_FLAGS: ${CMAKE_CXX_FLAGS}")
message(STATUS "CMAKE_FRAMEWORK_SUFFIX: ${CMAKE_FRAMEWORK_SUFFIX}")

# 引入 ffmpeg
find_package(PkgConfig REQUIRED)
pkg_check_modules(ffmpeg REQUIRED IMPORTED_TARGET libavcodec libavformat libavutil libavfilter)

# 添加子项目
# add_subdirectory(codecDemo)

# 获取源文件
AUX_SOURCE_DIRECTORY(${CMAKE_CURRENT_SOURCE_DIR}/src/ SOURCE_FILES)
AUX_SOURCE_DIRECTORY(${CMAKE_CURRENT_SOURCE_DIR}/codecDemo/src/ SOURCE_FILES)
AUX_SOURCE_DIRECTORY(${CMAKE_CURRENT_SOURCE_DIR}/muxDemo/src/ SOURCE_FILES)

# 打印源文件
FOREACH (F ${SOURCE_FILES})
    MESSAGE(STATUS "SOURCE_FILES: ${F}")
ENDFOREACH (F)

# 生成可执行文件
add_executable(main ${SOURCE_FILES})
target_link_libraries(main PRIVATE PkgConfig::ffmpeg)