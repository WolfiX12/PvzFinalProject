#pragma once

#include <string>
#include <vector>

enum class UITokenType {
    Identifier,
    String,
    Number,
    Percent,

    OpenBrace,
    CloseBrace,

    Colon,

    End
};

struct UIToken {
    UITokenType type;
    std::string value;
};

class UITokenizer {
public:

    std::vector<UIToken> tokenize(
        const std::string& source
    );
};