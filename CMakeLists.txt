cmake_minimum_required(VERSION 3.20)
project(EmberSword CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(rpg
    src/main.cpp
    src/core/Character.cpp
    src/core/Player.cpp
    src/core/Hero.cpp
    src/core/Enemy.cpp
    src/core/Boss.cpp
    src/core/Item.cpp
    src/game/GameState.cpp
    src/game/Balance.cpp
    src/game/ItemLibrary.cpp
    src/game/Game.cpp
    src/game/SelfTest.cpp
    src/story/Scene.cpp
    src/story/Effect.cpp
    src/story/ScriptLoader.cpp
    src/story/StoryEngine.cpp
    src/story/Validator.cpp
    src/battle/ActionLog.cpp
    src/battle/Battle.cpp
    src/save/SaveManager.cpp
    src/ui/Console.cpp
    src/ui/Text.cpp
    src/ui/Canvas.cpp
    src/ui/Renderer.cpp
    src/ui/Screens.cpp
)

target_include_directories(rpg PRIVATE src)

if(MSVC)
    target_compile_options(rpg PRIVATE /W4 /utf-8)
else()
    target_compile_options(rpg PRIVATE -Wall -Wextra -Wpedantic)
    if(WIN32)
        target_link_options(rpg PRIVATE -static)
    endif()
endif()

# 讓 build/ 目錄自帶 data/，artifact 解壓即可執行
add_custom_command(TARGET rpg POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/data
            $<TARGET_FILE_DIR:rpg>/data)
