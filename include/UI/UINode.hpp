    #pragma once

    #include "UITypes.hpp"

    #include <memory>
    #include <string>
    #include <vector>

    class UINode {
    private:
        UIElementType type;
        UIElementData data;

        UINode* parent = nullptr;

        std::vector<std::unique_ptr<UINode>> children;

    public:

        UINode(
            UIElementType type,
            const std::string& name
        )
            : type(type) {
            data.name = name;
        }

        UIElementType getType() const {
            return type;
        }

        UIElementData& getData() {
            return data;
        }

        const UIElementData& getData() const {
            return data;
        }

        UINode* getParent() const {
            return parent;
        }

        UINode* addChild(
            std::unique_ptr<UINode> child
        ) {
            child->parent = this;

            UINode* result = child.get();

            children.push_back(
                std::move(child)
            );

            return result;
        }

        const std::vector<
            std::unique_ptr<UINode>
        >& getChildren() const {
            return children;
        }
    };