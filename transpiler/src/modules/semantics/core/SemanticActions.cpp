#include "semantics/core/SemanticActions.hpp"

SemanticActions::SemanticActions(SemanticAnalyzer &analyzer)
    : analyzer(analyzer)
{
}

bool SemanticActions::is_assignable(const AST &expression)
{
    return this->is_variable(expression) || this->is_object_property(expression) || this->is_array_element(expression);
}
