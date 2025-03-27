cmake_minimum_required(VERSION 3.10)

project(raven-lune)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)
find_package(SDL3_mixer REQUIRED)
find_package(SDL3_ttf REQUIRED)
find_package(FFmpeg REQUIRED)

add_subdirectory("bmsparser")

add_executable(raven-lune
    "src/main.cpp"
    "src/core/App.cpp"
    "src/core/Scene.cpp"
    "src/core/file.cpp"
    "src/core/font.cpp"
    "src/core/audio.cpp"
    "src/core/image.cpp"
    "src/core/video.cpp"
    "src/core/bga.cpp"
    "src/core/keys.cpp"
    "src/scenes/TitleScene.cpp"
    "src/scenes/ListScene.cpp"
    "src/scenes/KeysScene.cpp"
    "src/scenes/PlayScene.cpp"
    "src/scenes/ResultScene.cpp"
)

target_compile_definitions(raven-lune PRIVATE
    ${FFMPEG_DEFINITIONS}
)
target_include_directories(raven-lune PRIVATE
    ${FFMPEG_INCLUDE_DIRS}
)
target_link_libraries(raven-lune
    bmsparser
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_mixer::SDL3_mixer
    SDL3_ttf::SDL3_ttf
    ${FFMPEG_LIBRARIES}
)

file(COPY "res/" DESTINATION "${CMAKE_BINARY_DIR}/res")
