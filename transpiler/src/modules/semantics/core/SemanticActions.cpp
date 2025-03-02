#include "semantics/core/SemanticActions.hpp"

SemanticActions::SemanticActions() : global_symbol_table(GlobalSymbolTable::get_instance())
{
}

bool SemanticActions::is_assignable(const AST &expression)
{
    return this->is_variable(expression) || this->is_object_property(expression) || this->is_array_element(expression);
}
