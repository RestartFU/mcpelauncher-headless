cmake_minimum_required (VERSION 3.13...4.0)

project(gamewindow LANGUAGES CXX)

add_library(gamewindow include/game_window.h include/game_window_manager.h src/game_window_manager.cpp src/game_window_error_handler.cpp src/joystick_manager.cpp src/window_headless.h src/window_headless.cpp)
target_include_directories(gamewindow PUBLIC include/)
target_link_libraries(gamewindow PUBLIC EGL)
