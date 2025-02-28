#include "semantics/SemanticAnalyzer.hpp"

SemanticAnalyzer::SemanticAnalyzer(SemanticStrategy *semantic_strategy)
{
    this->semantic_actions = semantic_strategy->get_semantic_actions_instance();
    this->semantic_ast_actions = semantic_strategy->get_semantic_ast_actions_instance();
}

bool SemanticAnalyzer::semantic_analysis(const Rule &rule, const AST &ast)
{
    // Get the rule's semantic action
    return false;
}

DataType SemanticAnalyzer::infer_type(const AST &expression) const
{
    return DataType(DataType::DataTypeEnum::INT); // For now, we just return INT
}

const AST &SemanticAnalyzer::get_ast() const
{
    return this->semantic_ast_actions->get_ast();
}

void SemanticAnalyzer::semantic_build_ast(const Rule &r)
{
    this->semantic_ast_actions->perform_semantic_action(r);
}
