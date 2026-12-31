cmake_minimum_required(VERSION 3.22)
project(ICS_Game_Arcade VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(ARCADE_BUILD_UI "Build the SFML game executable" ON)
option(ARCADE_BUILD_TESTS "Build the unit tests" ON)
option(ARCADE_FETCH_SFML "Download and build SFML 3 if it is not installed" ON)

if(MSVC)
  set(ARCADE_WARNINGS /W4 /permissive-)
else()
  set(ARCADE_WARNINGS -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()

find_package(SQLite3 REQUIRED)
# CMake 4 renamed the imported target; older versions only provide SQLite::SQLite3.
if(TARGET SQLite3::SQLite3)
  set(ARCADE_SQLITE SQLite3::SQLite3)
else()
  set(ARCADE_SQLITE SQLite::SQLite3)
endif()

# Game rules, high scores, menu parsing and font lookup: no SFML, so they test headless.
add_library(arcade_core STATIC
  src/core/game2048.cpp
  src/core/maze.cpp
  src/core/snake.cpp
  src/core/score_store.cpp
  src/core/menu.cpp
  src/core/fonts.cpp)
target_include_directories(arcade_core PUBLIC include)
target_link_libraries(arcade_core PUBLIC ${ARCADE_SQLITE})
target_compile_options(arcade_core PRIVATE ${ARCADE_WARNINGS})

if(ARCADE_BUILD_UI)
  find_package(SFML 3 COMPONENTS Graphics Window System QUIET)
  if(NOT SFML_FOUND)
    if(NOT ARCADE_FETCH_SFML)
      message(FATAL_ERROR "SFML 3 not found. Install it (e.g. libsfml-dev on Ubuntu 25.04+) or enable ARCADE_FETCH_SFML.")
    endif()
    message(STATUS "SFML 3 not found: fetching SFML 3.0.2 (needs X11/OpenGL/FreeType development packages on Linux)")
    include(FetchContent)
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(SFML
      GIT_REPOSITORY https://github.com/SFML/SFML.git
      GIT_TAG 3.0.2
      GIT_SHALLOW ON
      SYSTEM)
    FetchContent_MakeAvailable(SFML)
  endif()

  add_executable(arcade
    src/main.cpp
    src/ui/snake_ui.cpp
    src/ui/maze_ui.cpp
    src/ui/game2048_ui.cpp
    src/ui/screenshot.cpp)
  target_link_libraries(arcade PRIVATE arcade_core SFML::Graphics)
  target_compile_definitions(arcade PRIVATE ARCADE_VERSION="${PROJECT_VERSION}")
  target_compile_options(arcade PRIVATE ${ARCADE_WARNINGS})
  install(TARGETS arcade RUNTIME DESTINATION bin)
endif()

if(ARCADE_BUILD_TESTS)
  enable_testing()
  add_executable(arcade_tests tests/test_core.cpp)
  target_link_libraries(arcade_tests PRIVATE arcade_core)
  target_compile_options(arcade_tests PRIVATE ${ARCADE_WARNINGS})
  add_test(NAME core COMMAND arcade_tests)
  if(ARCADE_BUILD_UI)
    # The menu must exit cleanly on "4" and on end of input (it used to loop forever).
    add_test(NAME menu_exit COMMAND sh -c "printf '4\\n' | $<TARGET_FILE:arcade> --db :memory:")
    add_test(NAME menu_eof COMMAND sh -c "printf 'abc\\n' | $<TARGET_FILE:arcade> --db :memory:")
    add_test(NAME version COMMAND arcade --version)
    set_tests_properties(menu_exit menu_eof PROPERTIES PASS_REGULAR_EXPRESSION "Goodbye!")
    set_tests_properties(menu_eof PROPERTIES TIMEOUT 10)
  endif()
endif()
