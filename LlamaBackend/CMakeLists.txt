cmake_minimum_required(VERSION 3.15)
project(LlamaOpenVINOServer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BASE_OV_PATH "${CMAKE_CURRENT_SOURCE_DIR}/openvino_genai_windows_2026.3.1.0_x86_64")

include_directories("${CMAKE_CURRENT_SOURCE_DIR}")
include_directories("${BASE_OV_PATH}/runtime/include")

link_directories("${BASE_OV_PATH}/runtime/lib/intel64/Release")

add_executable(LlamaOpenVINOServer main.cpp)

target_link_libraries(LlamaOpenVINOServer PRIVATE 
    "${BASE_OV_PATH}/runtime/lib/intel64/Release/openvino.lib"
    "${BASE_OV_PATH}/runtime/lib/intel64/Release/openvino_genai.lib"
)


set(OV_RUNTIME_BIN "${BASE_OV_PATH}/runtime/bin/intel64/Release")

add_custom_command(TARGET LlamaOpenVINOServer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${OV_RUNTIME_BIN}"
            "$<TARGET_FILE_DIR:LlamaOpenVINOServer>"
    COMMENT "Copying OpenVINO runtime DLLs beside the executable"
)

set(TBB_RUNTIME_BIN "${BASE_OV_PATH}/runtime/3rdparty/tbb/bin")

add_custom_command(TARGET LlamaOpenVINOServer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${TBB_RUNTIME_BIN}"
            "$<TARGET_FILE_DIR:LlamaOpenVINOServer>"
    COMMENT "Copying TBB runtime DLLs beside the executable"
)