cmake_minimum_required(VERSION 3.12..4.4.3)

project("SDL3Workspace" CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SDL3_DIRECTORY "${CMAKE_SOURCE_DIR}/external/SDL3")
set(SDL3_TTF_DIRECTORY "${CMAKE_SOURCE_DIR}/external/SDL3_ttf")
set(SDL3_IMAGE_DIRECTORY "${CMAKE_SOURCE_DIR}/external/SDL3_image")

file(GLOB_RECURSE SDL3_WORKSPACE_SRC_FILES CONFIGURE_DEPENDS
    "src/*.cpp" "src/*.hpp"
)
add_executable(${PROJECT_NAME} ${SDL3_WORKSPACE_SRC_FILES})

target_include_directories(${PROJECT_NAME} PRIVATE
    "${SDL3_DIRECTORY}/include"
    "${SDL3_TTF_DIRECTORY}/include"
    "${SDL3_IMAGE_DIRECTORY}/include"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    "${SDL3_DIRECTORY}/lib/SDL3.lib"
    "${SDL3_TTF_DIRECTORY}/lib/SDL3_ttf.lib"
    "${SDL3_IMAGE_DIRECTORY}/lib/SDL3_image.lib"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${SDL3_DIRECTORY}/lib/SDL3.dll"
    "${SDL3_TTF_DIRECTORY}/lib/SDL3_ttf.dll"
    "${SDL3_IMAGE_DIRECTORY}/lib/SDL3_image.dll"
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
)