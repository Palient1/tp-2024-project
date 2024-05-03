cmake_minimum_required(VERSION 3.16)
project(Magictorio)

set(CMAKE_CXX_STANDARD 20)

option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.x)
FetchContent_MakeAvailable(SFML)

add_executable(
        Magictorio
        src/Animation.cpp
        src/Animator.cpp
        src/Barrier.cpp
        src/Entity.cpp
        src/Item.cpp
        src/TileMap.cpp
        src/Utils.cpp
        src/main.cpp
        src/MapInteraction.cpp
        src/MovementAnalyzer.cpp
        src/RenderObject.cpp
        src/Storage.cpp
        src/StorageSlot.cpp
        src/MapSamples.cpp
        src/MapObject.cpp
        src/AllMapObjects.cpp
        src/Collision.cpp
        src/MapObjectInteraction.cpp
)

target_include_directories(
        Magictorio PUBLIC
        textures
        include
)

file(COPY textures DESTINATION ${CMAKE_BINARY_DIR})

target_link_libraries(Magictorio PUBLIC sfml-graphics sfml-audio sfml-system sfml-window  )