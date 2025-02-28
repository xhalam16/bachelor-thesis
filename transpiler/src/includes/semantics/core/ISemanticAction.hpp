#pragma once
#include "parser/grammar/Rule.hpp"

class ISemanticAction
{

public:
    virtual void perform_semantic_action(const Rule &rule) = 0;

    virtual ~ISemanticAction() = default;
};
