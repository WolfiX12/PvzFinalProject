#include "UIParser.hpp"

#include <fstream>
#include <iostream>
#include <sstream>

bool UIParser::check(
    UITokenType type
) const {

    return tokens[current].type == type;
}


UIToken UIParser::advance() {

    return tokens[current++];
}


bool UIParser::match(
    UITokenType type
) {

    if (!check(type)) {
        return false;
    }

    ++current;
    return true;
}


std::string UIParser::expectIdentifier() {

    if (!check(UITokenType::Identifier)) {

        throw std::runtime_error(
            "Expected identifier"
        );
    }

    return advance().value;
}


std::string UIParser::expectString() {

    if (!check(UITokenType::String)) {

        throw std::runtime_error(
            "Expected string"
        );
    }

    return advance().value;
}


float UIParser::expectNumber() {

    if (!check(UITokenType::Number)) {

        throw std::runtime_error(
            "Expected number"
        );
    }

    return std::stof(
        advance().value
    );
}


void UIParser::expect(
    UITokenType type
) {

    if (!match(type)) {

        throw std::runtime_error(
            "Unexpected token"
        );
    }
}


std::unique_ptr<UINode>
UIParser::parseElement() {

    const std::string typeName =
        expectIdentifier();

    std::string name;

    UIElementType type;


    // =====================================================
    // MainScreen
    // =====================================================

    if (typeName == "MainScreen") {

        type = UIElementType::MainScreen;

        // MainScreen не требует имени
        name = "MainScreen";
    }

    // =====================================================
    // Остальные элементы требуют имя
    // =====================================================

    else {

        name = expectIdentifier();


        if (typeName == "Frame") {
            type = UIElementType::Frame;
        }
        else if (typeName == "Button") {
            type = UIElementType::Button;
        }
        else if (typeName == "Image") {
            type = UIElementType::Image;
        }
        else if (typeName == "Text") {
            type = UIElementType::Text;
        }
        else {

            throw std::runtime_error(
                "Unknown UI element: " +
                typeName
            );
        }
    }


    auto node =
        std::make_unique<UINode>(
            type,
            name
        );


    expect(
        UITokenType::OpenBrace
    );


    parseProperties(
        *node
    );


    expect(
        UITokenType::CloseBrace
    );


    return node;
}


void UIParser::parseProperties(
    UINode& node
) {

    while (
        !check(UITokenType::CloseBrace) &&
        !check(UITokenType::End)
    ) {

        const std::string property =
            expectIdentifier();


        // position
        if (property == "position") {

            float x =
                expectNumber();

            match(
                UITokenType::Percent
            );

            float y =
                expectNumber();

            match(
                UITokenType::Percent
            );

            node.getData().position = {
                x / 100.f,
                y / 100.f
            };

            continue;
        }


        // size
        if (property == "size") {

            float width =
                expectNumber();

            match(
                UITokenType::Percent
            );

            float height =
                expectNumber();

            match(
                UITokenType::Percent
            );

            node.getData().size = {
                width / 100.f,
                height / 100.f
            };

            continue;
        }


        // aspect
        if (property == "aspect") {

            float width =
                expectNumber();

            expect(
                UITokenType::Colon
            );

            float height =
                expectNumber();

            if (height <= 0.f) {
                throw std::runtime_error(
                    "Aspect height must be greater than zero"
                );
            }

            node.getData().hasAspect = true;

            node.getData().aspectRatio =
                width / height;

            continue;
        }


        // texture
        if (property == "texture") {

            node.getData().texture =
                expectString();

            continue;
        }


        // text
        if (property == "text") {

            node.getData().text =
                expectString();

            continue;
        }


        // Вложенный элемент
        if (
            property == "Frame" ||
            property == "Button" ||
            property == "Image" ||
            property == "Text"
        ) {

            // Возвращаемся на один токен назад,
            // чтобы parseElement() мог его обработать.
            --current;

            auto child =
                parseElement();

            node.addChild(
                std::move(child)
            );

            continue;
        }

        if (property == "setView") {

            const std::string value =
                expectIdentifier();

            if (value == "true") {
                node.getData().view.enabled = true;
            }
            else if (value == "false") {
                node.getData().view.enabled = false;
            }
            else {
                throw std::runtime_error(
                    "setView expects true or false"
                );
            }

            continue;
        }


        throw std::runtime_error(
            "Unknown property: " +
            property
        );
    }
}


std::unique_ptr<UINode>
UIParser::parseFile(
    const std::string& filename
) {

    std::ifstream file(filename);

    if (!file) {

        throw std::runtime_error(
            "Cannot open UI file: " +
            filename
        );
    }


    std::stringstream buffer;

    buffer << file.rdbuf();


    UITokenizer tokenizer;

    tokens =
        tokenizer.tokenize(
            buffer.str()
        );

    current = 0;


    return parseElement();
}