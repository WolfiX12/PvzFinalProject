#pragma once

#include <string>

struct UIVector2 {
    float x = 0.f;
    float y = 0.f;
};

struct UISize {
    float width = 0.f;
    float height = 0.f;
};

struct UIViewSettings {
    bool enabled = false;

    float width = 0.f;
    float height = 0.f;
};

struct UIElementData {
    std::string name;

    UIVector2 position;
    UISize size;

    // Aspect НЕ задан по умолчанию
    bool hasAspect = false;
    float aspectRatio = 0.0f;

    std::string texture;
    std::string text;

    UIViewSettings view;
};

enum class UIElementType {
    MainScreen,
    Frame,
    Button,
    Image,
    Text
};