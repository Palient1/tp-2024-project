cmake_minimum_required(VERSION 3.16)
project(Magictorio)

set(CMAKE_CXX_STANDARD 20)

option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.x)
FetchContent_MakeAvailable(SFML)

add_executable(Magictorio
        src/Animation.cpp
        include/Animation.h
        include/AnimationName.h
        include/Animator.h
        src/Animator.cpp
        include/Barrier.h
        src/Barrier.cpp
        include/Entity.h
        src/Entity.cpp
        include/EntityMovement.h
        src/EntityMovement.cpp
#        include/Inventory.h
#        src/Inventory.cpp
        include/Item.h
        src/Item.cpp
        include/ItemName.h
        include/TileMap.h
        src/TileMap.cpp
        src/main.cpp)

file(COPY textures DESTINATION ${CMAKE_BINARY_DIR})


target_link_libraries(Magictorio PRIVATE sfml-graphics sfml-audio sfml-system sfml-window  )

#if(WIN32)
#  add_custom_command(
#          TARGET Magictorio
#          COMMENT "Copy OpenAL DLL"
#          PRE_BUILD COMMAND ${CMAKE_COMMAND} -E copy ${SFML_SOURCE_DIR}/extlibs/bin/$<IF:$<EQUAL:${CMAKE_SIZEOF_VOID_P},8>,x64,x86>/openal32.dll $<TARGET_FILE_DIR:Magictorio>
#          VERBATIM)
#endif()
#
#install(TARGETS Magictorio)