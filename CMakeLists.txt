cmake_minimum_required(VERSION 4.2)
project(PvzFinalProject)

set(CMAKE_CXX_STANDARD 20)

find_package(SFML 3 COMPONENTS Graphics Window System Audio REQUIRED)

add_executable(PvzFinalProject main.cpp
        include/Grid.h
        include/Entity.h
        scr/Entity.cpp
        include/Plant.h
        scr/Plant.cpp
        include/Zombie.h
        scr/Zombie.cpp
        include/SaveManager.h
        scr/SaveManager.cpp
        include/Peashooter.h
        scr/Peashooter.cpp
        include/Signals.hpp
        include/SoundManager.hpp
        include/Button.hpp
        include/Scene.hpp
        include/SceneManager.hpp
        include/MenuScene.hp
        scr/MenuScene.cpp
        include/ButtonStyle.hpp
        include/UI/UITypes.hpp
        include/UI/UINode.hpp
        include/UI/UITokenizer.cpp
        include/UI/UITokenizer.hpp
        include/UI/UIParser.hpp
        include/UI/UIParser.hpp
        include/UI/UIParser.cpp
        include/UI/UIManager.hpp
        include/UI/UIManager.hpp
        include/UI/UIManager.cpp
        include/UI/UIElement.hpp
        include/UI/UIImage.hpp
        include/UI/UIButton.hpp
        include/UI/UIText.hpp
        include/UI/UIFrame.hpp
        include/GameScene.hp
        scr/GameScene.cpp)


target_link_libraries(PvzFinalProject PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)
file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/assets" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")