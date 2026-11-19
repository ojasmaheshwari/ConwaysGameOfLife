cmake_minimum_required(VERSION 3.16)
project(GameOfLife LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SFML REQUIRED COMPONENTS Graphics Window System Audio)

add_executable(${PROJECT_NAME}
	src/main.cpp
	src/initial_configs.cpp
	src/game.h src/game.cpp
	src/board.h src/board.cpp
	src/cell.h src/cell.cpp
	src/gameconfig.h src/gameconfig.cpp
	src/states/gamestate.h src/states/gamestate.cpp
	src/states/mainmenustate.h src/states/mainmenustate.cpp
	src/states/playstate.h src/states/playstate.cpp
	src/resourcemanager.h src/resourcemanager.cpp
	src/utils/positioning.h src/utils/positioning.cpp
	src/optionchooser.h
	src/states/configurestate.h src/states/configurestate.cpp
)

target_link_libraries(${PROJECT_NAME} SFML::Graphics SFML::Audio SFML::Window SFML::System)

file(COPY
	${CMAKE_CURRENT_SOURCE_DIR}/src/res/JetBrainsMonoNerdFont-Light.ttf
	${CMAKE_CURRENT_SOURCE_DIR}/src/res/choice_change.mp3
     DESTINATION
        ${CMAKE_CURRENT_BINARY_DIR})
