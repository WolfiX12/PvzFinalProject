#pragma once

#include "UINode.hpp"
#include "UITokenizer.hpp"

#include <memory>
#include <string>
#include <vector>

class UIParser {
private:

    std::vector<UIToken> tokens;
    size_t current = 0;

private:

    bool check(
        UITokenType type
    ) const;

    UIToken advance();

    bool match(
        UITokenType type
    );

    std::string expectIdentifier();

    std::string expectString();

    float expectNumber();

    void expect(
        UITokenType type
    );


    std::unique_ptr<UINode> parseElement();

    void parseProperties(
        UINode& node
    );

public:

    std::unique_ptr<UINode>
    parseFile(
        const std::string& filename
    );
};