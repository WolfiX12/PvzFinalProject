#include "UITokenizer.hpp"

#include <cctype>
#include <iostream>

std::vector<UIToken>
UITokenizer::tokenize(
    const std::string& source
) {
    std::vector<UIToken> tokens;

    size_t i = 0;

    while (i < source.size()) {

        char c = source[i];


        // Пробелы
        if (std::isspace(
            static_cast<unsigned char>(c)
        )) {
            ++i;
            continue;
        }


        // Комментарий //
        if (
            c == '/' &&
            i + 1 < source.size() &&
            source[i + 1] == '/'
        ) {

            i += 2;

            while (
                i < source.size() &&
                source[i] != '\n'
            ) {
                ++i;
            }

            continue;
        }


        // {
        if (c == '{') {

            tokens.push_back({
                UITokenType::OpenBrace,
                "{"
            });

            ++i;
            continue;
        }


        // }
        if (c == '}') {

            tokens.push_back({
                UITokenType::CloseBrace,
                "}"
            });

            ++i;
            continue;
        }


        // :
        if (c == ':') {

            tokens.push_back({
                UITokenType::Colon,
                ":"
            });

            ++i;
            continue;
        }


        // Строка
        if (c == '"') {

            ++i;

            std::string value;

            while (
                i < source.size() &&
                source[i] != '"'
            ) {

                value += source[i];
                ++i;
            }

            if (i < source.size()) {
                ++i;
            }

            tokens.push_back({
                UITokenType::String,
                value
            });

            continue;
        }


        // Число
        if (
            std::isdigit(
                static_cast<unsigned char>(c)
            ) ||
            c == '.' ||
            c == '-'
        ) {

            std::string value;

            while (
                i < source.size() &&
                (
                    std::isdigit(
                        static_cast<unsigned char>(
                            source[i]
                        )
                    ) ||
                    source[i] == '.'
                )
            ) {

                value += source[i];
                ++i;
            }

            tokens.push_back({
                UITokenType::Number,
                value
            });

            continue;
        }


        // Identifier
        if (
            std::isalpha(
                static_cast<unsigned char>(c)
            ) ||
            c == '_'
        ) {

            std::string value;

            while (
                i < source.size() &&
                (
                    std::isalnum(
                        static_cast<unsigned char>(
                            source[i]
                        )
                    ) ||
                    source[i] == '_' ||
                    source[i] == '.'
                )
            ) {

                value += source[i];
                ++i;
            }

            tokens.push_back({
                UITokenType::Identifier,
                value
            });

            continue;
        }


        // %
        if (c == '%') {

            tokens.push_back({
                UITokenType::Percent,
                "%"
            });

            ++i;
            continue;
        }


        // Неизвестный символ
        std::cerr
            << "Unknown UI character: "
            << c
            << '\n';

        ++i;
    }


    tokens.push_back({
        UITokenType::End,
        ""
    });

    return tokens;
}