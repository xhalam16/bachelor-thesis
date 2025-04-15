#include "semantics/SemanticAnalyzer.hpp"

SemanticAnalyzer::SemanticAnalyzer(SemanticStrategy *semantic_strategy)
{
    this->semantic_actions = semantic_strategy->get_semantic_actions_instance();
    this->semantic_ast_actions = semantic_strategy->get_semantic_ast_actions_instance();
}

bool SemanticAnalyzer::semantic_analysis(const Rule &r)
{
    // Get the rule's semantic action
    // std::cout << "semantic analysis for rule " << r.to_string() << std::endl;
    // return true;

    try
    {
        static size_t child_index = 0;

        // The actions build -- check need to be delayed by one command
        // this->semantic_build_ast(r);

        if (this->semantic_ast_actions->is_statement_end(r))
        {
            const AST &ast = this->get_ast();
            const AST_Node *const root = ast.get_root();
            bool perform_action = root->get_children_count() != 0;

            this->semantic_build_ast(r);
            if (perform_action)
            {

                const AST_Node *const child = root->get_child(child_index);
                child_index++;
                this->semantic_actions->perform_semantic_action(child);
            }
        }
        else
        {
            this->semantic_build_ast(r);
        }

        return true;
    }
    catch (const std::exception &e)
    {
        throw std::runtime_error("Semantic error: " + std::string(e.what()));
        return false;
    }
}

const AST &SemanticAnalyzer::get_ast() const
{
    const SemanticASTactions *ast_actions = this->semantic_ast_actions;
    return ast_actions->get_ast();
}

// Returns currently created AST node or nullptr if the node is still being created
void SemanticAnalyzer::semantic_build_ast(const Rule &r)
{
    this->semantic_ast_actions->perform_semantic_action(r);
}

void SemanticAnalyzer::handle_comment(const Comment &comment)
{
    this->semantic_ast_actions->append_comment(comment);
}

SemanticAnalyzer::~SemanticAnalyzer() noexcept
{
    delete this->semantic_actions;
    delete this->semantic_ast_actions;
}
