cmake_minimum_required(VERSION 3.21)
project(GraphicalTags LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SFML 2.5 or 2.6 (SFML 3 has a different API)
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/ConsoleApplication1)

add_executable(tags
    ${SRC_DIR}/main.cpp
    ${SRC_DIR}/Game.cpp
    ${SRC_DIR}/Menu.cpp
    ${SRC_DIR}/Solver.cpp
    ${SRC_DIR}/Demo.cpp
)
target_link_libraries(tags PRIVATE sfml-graphics sfml-window sfml-system)

# the game loads pictures and the font from the current folder: put them next to the program
foreach(asset Board.png Tiles.png DejaVuSans.ttf)
    add_custom_command(TARGET tags POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SRC_DIR}/${asset} $<TARGET_FILE_DIR:tags>)
endforeach()

if(WIN32)
    # SFML dlls next to the program, and Visual Studio starts it from that folder
    add_custom_command(TARGET tags POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:tags> $<TARGET_FILE_DIR:tags>
        COMMAND_EXPAND_LISTS)
    set_property(TARGET tags PROPERTY VS_DEBUGGER_WORKING_DIRECTORY $<TARGET_FILE_DIR:tags>)
endif()
