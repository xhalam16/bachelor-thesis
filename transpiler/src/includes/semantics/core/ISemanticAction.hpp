#pragma once
#include "utils/Utility.hpp"

// T specifies the type of the data that the semantic action will be perfomed based on
template <typename T>
class ISemanticAction
{

public:
    virtual void perform_semantic_action(const T &determinant) abstract;

    virtual ~ISemanticAction() = default;
};
