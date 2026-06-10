cmake_minimum_required(VERSION 3.12)
<<<<<<< HEAD

project(flare)

set(CMAKE_CXX_STANDARD 17)


add_subdirectory(${CMAKE_SOURCE_DIR}/plugins/glm)
add_subdirectory(${CMAKE_SOURCE_DIR}/plugins/glad)
add_subdirectory(${CMAKE_SOURCE_DIR}/plugins/glfw)
add_subdirectory(${CMAKE_SOURCE_DIR}/plugins/assimp)

include_directories(${CMAKE_SOURCE_DIR}/flare)

add_executable(${PROJECT_NAME})
file(GLOB_RECURSE source "${CMAKE_SOURCE_DIR}/flare/*.cpp" "${CMAKE_SOURCE_DIR}/flare/*.h" "${CMAKE_SOURCE_DIR}/flare/*.hpp")
target_sources(${PROJECT_NAME} PUBLIC ${source})

target_link_libraries(${PROJECT_NAME} glfw)

target_link_libraries(${PROJECT_NAME} glm)

target_link_libraries(${PROJECT_NAME} glad)

target_link_libraries(${PROJECT_NAME} assimp)
=======
project(flare)

# 设置 C++ 标准（根据需要调整）
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 构建类型（默认 Release）
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
endif()

# 查找 OpenGL（macOS 上会找到 OpenGL.framework）
find_package(OpenGL REQUIRED)

# 查找 GLFW（需要安装：brew install glfw）
find_package(glfw3 REQUIRED)

# 查找glm
find_package(glm REQUIRED)


if(APPLE)
# 告诉 CMake 去 /opt/homebrew 下寻找库文件
list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")
find_package(fmt REQUIRED)
endif()

# 设置glad
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/plugins/glad)

#设置stb_image
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/plugins/stb_image)

# 添加源文件
set(SRC 
"src/main.cpp" 
"src/shader_manager/shader_loader.h"
"src/shader_manager/shader.h"
"src/shader_manager/shader.cpp"
"src/texture_manager/texture.h"
"src/texture_manager/texture.cpp"
)

add_executable(${PROJECT_NAME} ${SRC})

target_link_libraries(${PROJECT_NAME} PRIVATE glad stb_image)

# 链接 OpenGL 框架和 GLFW 库以及glm库
target_link_libraries(${PROJECT_NAME}
    PRIVATE
    OpenGL::GL
    glfw
    glm::glm
)

# macOS 特定设置
if(APPLE)
    # 设置最低部署目标（可根据需要调整）
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "macOS deployment target" FORCE)
    
    # 屏蔽 OpenGL 废弃警告（代码仍可正常运行）
    target_compile_definitions(${PROJECT_NAME} PRIVATE GL_SILENCE_DEPRECATION=1)

    # 链接{fmt}库
    target_link_libraries(${PROJECT_NAME} PRIVATE fmt::fmt)
    
    # 可选：如果使用 OpenGL 3.2+ 核心特性，可以添加此定义
    # target_compile_definitions(${PROJECT_NAME} PRIVATE GL_DO_NOT_WARN_IF_MULTI_GL_VERSION_HEADERS_INCLUDED)
endif()
>>>>>>> main
