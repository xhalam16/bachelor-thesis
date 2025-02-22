#include "semantics/SemanticAnalyzer.hpp"

SemanticAnalyzer::SemanticAnalyzer(SemanticStrategy *semantic_strategy)
    : global_symbol_table(GlobalSymbolTable::get_instance()), local_symbol_tables(), rule_semantic_actions()
{
    this->rule_semantic_actions = semantic_strategy->get_rule_semantic_actions();
}

bool SemanticAnalyzer::semantic_analysis(const Rule &rule, const AST &ast)
{
    // Get the rule's semantic action
    return false;
}

DataType SemanticAnalyzer::infer_type(const AST &expression)
{
    return DataType(DataType::DataTypeEnum::INT); // For now, we just return INT
}

bool SemanticAnalyzer::add_variable(const std::string &name, bool in_class, bool in_function, const AST *rhs)
{
    DataType type(DataType::DataTypeEnum::UNKNOWN);

    if (rhs != nullptr)
    {
        type = this->infer_type(*rhs);
    }
    // TODO: if in class, we also need the class name

    if (!in_class && !in_function)
    {
        // add to global symbol table
        return this->global_symbol_table.add_variable(name, type);
    }
    else if (in_class)
    {
        // add to class symbol table
    }
    else if (in_function)
    {
        // add to local symbol table (top of stack)
    }
}
