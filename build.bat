@echo off
rem Local build: no cmake needed, just MinGW g++.
setlocal
if not exist build mkdir build

g++ -std=c++20 -O2 -Wall -Wextra -Wpedantic -static -Isrc ^
    src\main.cpp ^
    src\core\Character.cpp src\core\Player.cpp src\core\Hero.cpp ^
    src\core\Enemy.cpp src\core\Boss.cpp src\core\Item.cpp ^
    src\game\GameState.cpp src\game\Balance.cpp src\game\ItemLibrary.cpp ^
    src\game\Game.cpp src\game\SelfTest.cpp ^
    src\story\Scene.cpp src\story\Effect.cpp src\story\ScriptLoader.cpp ^
    src\story\StoryEngine.cpp src\story\Validator.cpp ^
    src\battle\ActionLog.cpp src\battle\Battle.cpp ^
    src\save\SaveManager.cpp ^
    src\ui\Console.cpp src\ui\Text.cpp src\ui\Canvas.cpp ^
    src\ui\Renderer.cpp src\ui\Screens.cpp ^
    -o build\rpg.exe || exit /b 1

build\rpg.exe --selftest || exit /b 1
echo.
echo BUILD OK  -^>  build\rpg.exe
