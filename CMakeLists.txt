cmake_minimum_required(VERSION 3.16)
project(game LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

set(SOURCES
    main.cpp
    src/Engine/Core.cpp
    src/Engine/Input.cpp
    src/Engine/Time.cpp
    src/Engine/Window.cpp
    src/Game/GameWorld.cpp
    src/Game/Player.cpp
    src/Game/Enemy.cpp
    src/Game/Bullet.cpp
    src/Utils/Math.cpp
    src/Utils/Random.cpp
)

add_executable(game ${SOURCES})

target_include_directories(game PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(game PRIVATE sfml-graphics sfml-window sfml-system)