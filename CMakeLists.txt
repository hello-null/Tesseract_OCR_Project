cmake_minimum_required(VERSION 3.10)

set(CMAKE_BUILD_TYPE Release)
set(CMAKE_GENERATOR "Visual Studio 17 2022")
set(CMAKE_GENERATOR_PLATFORM "x64")

project(OCRDemo)

set(CMAKE_CXX_STANDARD 17)

message(STATUS "C 编译器: ${CMAKE_C_COMPILER}")
message(STATUS "C 编译器版本: ${CMAKE_C_COMPILER_VERSION}")
message(STATUS "C 编译器 ID: ${CMAKE_C_COMPILER_ID}")          # 如 MSVC, GNU, Clang
message(STATUS "C++ 编译器: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ 编译器版本: ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "C++ 编译器 ID: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "构建类型: ${CMAKE_BUILD_TYPE}")                 # Debug/Release
message(STATUS "CMake 版本: ${CMAKE_VERSION}")
message(STATUS "生成器: ${CMAKE_GENERATOR}")                    # 如 "Visual Studio 17 2022"
message(STATUS "工具集: ${CMAKE_GENERATOR_TOOLSET}")            # 例如 MSVC 工具集版本


# OpenCV
set(OPENCV_ROOT "D:/OpenCV4.10.0/opencv/build")
include_directories(${OPENCV_ROOT}/include)
link_directories(${OPENCV_ROOT}/x64/vc16/lib)  # 根据你的编译器版本调整

# find_package(OpenCV 4.10.0 REQUIRED)

message(STATUS "OpenCV_VERSION: ${OpenCV_VERSION}")          # OpenCV 版本号
message(STATUS "OpenCV_DIR: ${OpenCV_DIR}")                   # 找到的 OpenCVConfig.cmake 所在目录
message(STATUS "OpenCV_LIBS: ${OpenCV_LIBS}")                 # 待链接的库列表（可能是目标，也可能是库文件路径）
message(STATUS "OpenCV_INCLUDE_DIRS: ${OpenCV_INCLUDE_DIRS}") # 头文件目录




set(TE_ROOT "F:/SoftWare/vcpkg/vcpkg/installed/x64-windows")
include_directories(${TE_ROOT}/include)
link_directories(${TE_ROOT}/lib)  # 根据你的编译器版本调整

# 查找并引入OpenCV和Tesseract
# find_package(tesseract 5.5 REQUIRED)

message(STATUS "Tesseract_LIBRARIES = ${Tesseract_LIBRARIES}")
message(STATUS "Tesseract_INCLUDE_DIRS = ${Tesseract_INCLUDE_DIRS}")

# 添加可执行文件
add_executable(OCRDemo main.cpp)

# 链接库文件
target_link_libraries(OCRDemo PRIVATE opencv_world4100.lib tesseract55.lib)