/**
 * @file ISemanticAction.hpp
 * @brief Header file for the Semantic Action interface
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#pragma once
#include "utils/Utility.hpp"

// T specifies the type of the data that the semantic action will be perfomed based on

/**
 * @interface ISemanticAction
 *
 * @brief Interface for various semantic action (AST, semantic validity)
 */
template <typename T>
class ISemanticAction
{

public:
    virtual void perform_semantic_action(const T &determinant) abstract;

    virtual ~ISemanticAction() = default;
};
