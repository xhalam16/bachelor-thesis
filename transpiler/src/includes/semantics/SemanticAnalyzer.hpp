#pragma once
#include "SemanticStrategy.hpp"
#include "semantics/symtable/SymbolTable.hpp"
#include "semantics/symtable/GlobalSymbolTable.hpp"
#include "semantics/symtable/ClassSymbolTable.hpp"

class SemanticAnalyzer
{

    GlobalSymbolTable &global_symbol_table;
    std::stack<SymbolTable *> local_symbol_tables;

    std::vector<RuleSemanticActionMapping> rule_semantic_actions;

    // Make it friend so it can access the tables
    friend class SemanticActions;

public:
    DataType infer_type(const AST &expression);

    SemanticAnalyzer(SemanticStrategy *semantic_strategy);

    bool semantic_analysis(const Rule &rule, const AST &ast);

    bool add_variable(const std::string &name, bool in_class, bool in_function, const AST *rhs = nullptr);
};
