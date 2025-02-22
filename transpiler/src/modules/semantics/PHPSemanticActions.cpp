#include "semantics/PHPSemanticActions.hpp"
#include <vector>

PHPSemanticActions::PHPSemanticActions(SemanticAnalyzer &analyzer)
    : SemanticActions(analyzer)
{
}

bool PHPSemanticActions::is_object_property(const AST &expression)
{
    // TODO: Implement this
    return false;
}

bool PHPSemanticActions::is_array_element(const AST &expression)
{
    // TODO: Implement this
    return false;
}
bool PHPSemanticActions::is_variable(const AST &expression)
{
    // Logic for checking if expression is a variable
    const std::vector<PHPTokenType> terminal_nodes =
        expression.get_root()->get_terminal_nodes_types<PHPTokenType>();

    const std::vector<PHPTokenType> expected_types = {
        PHPTokenType::T_DOLLAR, PHPTokenType::T_IDENTIFIER};

    std::vector<PHPTokenType> terminal_nodes_non_eps_types;

    return terminal_nodes_non_eps_types == expected_types;
}

bool PHPSemanticActions::semantic_assign(const AST &ast)
{
    // Logic for semantic assign
    // We need to check:
    // 1. Is the left side assignable? (variable, object property, array element)
    // 2. Validate left side (using other semantic actions)
    // 3. Infer type of right side and update left side's type
    const AST_NonterminalNode *root = ast.get_root();

    // We know for a fact that the first child is nonterminal (EXPRESSION)
    const AST left_side(static_cast<AST_NonterminalNode *>(root->get_child(0)), false);

    // We know for a fact that the third child is nonterminal (EXPRESSION)
    const AST right_side(static_cast<AST_NonterminalNode *>(root->get_child(2)), false);

    if (!this->is_assignable(left_side))
    {
        // Error: Left side is not assignable
        return false;
    }
}
