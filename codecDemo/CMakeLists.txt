AUX_SOURCE_DIRECTORY(${CMAKE_CURRENT_SOURCE_DIR}/src/ CODEC_SOURCE_FILES)

# 打印源文件
FOREACH (F ${CODEC_SOURCE_FILES})
    MESSAGE(STATUS "CODEC_SOURCE_FILES: ${F}")
ENDFOREACH (F)

# 生成可执行文件
# add_executable(codec_main ${CODEC_SOURCE_FILES})
# target_link_libraries(codec_main PRIVATE PkgConfig::ffmpeg)