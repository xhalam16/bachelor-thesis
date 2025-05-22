/**
 * @file PythonSemanticASTactions.cpp
 * @brief Implementation file for the PythonSemanticASTactions class
 *
 * @author Marek Halamka (xhalam16)
 * @date March 2025
 */

#include "semantics/PythonSemanticASTactions.hpp"

PythonSemanticASTactions::PythonSemanticASTactions(const std::string &root_value) : SemanticASTactions(root_value), next_string_dtype(false)
{
}

bool PythonSemanticASTactions::is_statement_end(const Rule &r) const
{
    return r.get_lhs() == "STATEMENT" || r.key() == "PROGRAM->EOF";
}

std::unordered_set<DataType> PythonSemanticASTactions::types_from_string(const std::string &type_str) const
{
    return DataType::from_string(type_str, Language::PYTHON);
}

bool PythonSemanticASTactions::is_ctor_name(const std::string &name) const
{
    return name == "__init__";
}

void PythonSemanticASTactions::ast_handle_param(AST_Node *param)
{
    this->append_or_override(param->get_value(), param->get_type(), QDIR::BACK);
    delete param;
}

Language PythonSemanticASTactions::lang() const
{
    return Language::PYTHON;
}

bool PythonSemanticASTactions::is_assign_op(const std::string &op) const
{
    const std::vector<std::string> assignments = {":="};

    return VectorUtils::contains(assignments, op);
}

inline void PythonSemanticASTactions::ast_PARAMETER(AST_Node **param_type, AST_Node *params)
{
    // Associated with rule PARAMETERS -> VARIABLE PARAMETERSREST
    // Creates new AST node Parameter
    // Returns the new AST node

    this->set_next_id_type(IDType::PARAMETER);
    // this->ast_PARAMETER(helper_ptr);
    AST_Node *param_t = this->make_tree("ParamType", Node::DATATYPE);
    AST_Node *param = this->make_tree("Parameter", Node::VARIABLE);
    param_t->add_child(param);

    params->add_child(param_t);
    this->add_to_queue(param);

    *param_type = param_t;
}

inline void PythonSemanticASTactions::ast_REGULAR_ASSIGN(AST_Node **assign_node)
{
    AST_Node *lhs = this->make_tree("LHS", Node::EXPRESSION);
    AST_Node *rhs = this->make_tree("RHS", Node::EXPRESSION);

    AST_Node *assign = this->make_tree("Assign", Node::ASSIGN, lhs, rhs);

    *assign_node = assign;

    this->add_tree_node(assign, QDIR::BACK);

    this->add_n_to_queue({rhs, lhs});
}

inline void PythonSemanticASTactions::perform_semantic_action(const Rule &r)
{

    // const std::string rule_key = r.key();
    const Rule &rule = r;
    static AST_Node *helper_ptr = nullptr;
    static std::stack<AST_Node *> if_nodes;
    static std::stack<AST_Node *> try_nodes;
    static AST_Node *block_ptr = nullptr; // Used for class body

    static AST_Node *param_type = nullptr;
    static AST_Node *assign_node = nullptr;

    static std::string foreach_key = "";
    static std::string foreach_val = "";

    static std::string current_method_name = "";

    // this->print_queue();
    VERBOSE_OUT("Performing semantic action for rule: " + rule.to_string());

    if (rule.is("STATEMENT", "CLASSDEF"))
    {
        this->ast_STATEMENT_CLASSDEF();
    }
    else if (rule.is("CLASSDEF", "class", "CLASSNAME", "INHERITANCE", ":", "CLASSBLOCK"))
    {
        // store inheritance node in helper_ptr
        block_ptr = this->ast_CLASSDEF_CLASSNAME_INHERITANCE_CLASSB(&helper_ptr);
    }
    else if (rule.is("CLASSNAME", "IDENTIFIER"))
    {
        // this->ast_CLASSNAME_IDENTIFIER();
        // this->next_id_class_def_name = true;
        // Change only if it is not already inheritance
        IDType next_id = this->get_next_id_type();
        if (next_id != IDType::INHERITANCE && next_id != IDType::DATATYPE)
            // next_id = IDType::CLASS_NAME;
            this->set_next_id_type(IDType::CLASS_NAME);
    }
    else if (rule.is("INHERITANCE", "(", "CLASSNAME", ")"))
    {
        this->ast_INHERITANCE_extends_CLASSNAME();
        helper_ptr = nullptr; // we dont need it anymore
        // this->next_id_type = IDType::INHERITANCE;
        this->set_next_id_type(IDType::INHERITANCE);
    }
    else if (rule.is("INHERITANCE", ""))
    {
        this->pop();
        // delete helper_ptr; // since no inheritance, delete the node
        helper_ptr->remove_self_from_parent();
        helper_ptr = nullptr;
    }
    else if (rule.get_lhs() == "CLASSSTATEMENT")
    {
        // Based on their name
        this->ast_ACCESSMODIFIER("public", block_ptr);
    }
    else if (rule.is("IDENTIFIER", "identifier"))
    {
        const std::string &id_value = r.get_terminal_substitution(rule.get_lead_symbol());
        if (this->get_next_id_type() == IDType::METHOD_NAME)
        {
            if (!this->is_ctor_name(id_value))
            {
                member_name_to_access_specifier(id_value);
                AST_Node *func_name = this->get_queue_front(false);

                func_name->get_grandparent()->set_value(access_spec_to_string());
                this->set_currently_used_access_specifier(get_access_specifier());
                // this->fill_symtable(id_value, IDType::METHOD_CHANGE_ACCESS, get_access_specifier());
            }

            current_method_name = id_value;
        }

        this->ast_IDENTIFIER_identifier(id_value);
    }
    else if (rule.is("CLASSBODYCONTENT", "pass", "COMMANDSEPARATOR") ||
             rule.is("CLASSBODYCONTENTREST", ""))
    {
        reset_access_specifier();
        this->set_current_class_symbol_table(nullptr);

        block_ptr = nullptr;
    }
    else if (is_expression_op_expression(r))
    {
        const std::string &op = r.get_rhs()[1];

        this->expression_operator_expression(op);
    }
    else if (is_op_expression(r))
    {
        const std::string &op = r.get_lead_symbol();
        this->expression_operator_expression(op, false);
    }
    else if (rule.is("EXPRESSION", "OPERAND") ||
             rule.is("EXPRESSION", "OPERAND", "EXPREST") ||
             rule.is("EXPREST", ""))
    {
        this->set_next_id_expression(false);

        if (rule.is("EXPRESSION", "OPERAND") && this->get_queue().size() == 0)
        {
            AST_Node *operand = new AST_Node("Operand", Node::EXPRESSION);
            this->add_tree_node(operand);
            this->add_to_queue(operand);
        }

        if (rule.is("EXPREST", "") && this->get_queue().size() > 0)
        {
            // this->pop(QDIR::BACK);
            if (this->get_queue_back(false)->get_type() != Node::EXPRESSION)
            {
                AST_Node *last_front = this->get_queue_front(false);
                AST_Node *last = this->get_queue_back(false);
                if (last_front->get_type() == Node::BLOCK && last_front->get_value() == "Arguments" &&
                    this->get_queue().size() == 1)
                {
                    last_front->transfer_children_to_parent();
                    last_front->remove_self_from_parent();
                    this->pop();
                }
                // if (last->get_type() != Node::BLOCK)
                if (last->get_type() != Node::BLOCK &&
                    last->get_type() != Node::ARRAY &&
                    last->get_type() != Node::DICT)
                {
                    this->pop(QDIR::BACK);
                    // last->remove_self_from_parent();
                }
            }
        }
    }
    else if (rule.is("OPERAND", "VARIABLE", "VARREST"))
    {
        this->set_next_id_expression(true);
    }
    else if (rule.is("EXPORASSIGN", "EXPRESSIONLHS", "EXPORASSIGNREST"))
    {
        this->ast_REGULAR_ASSIGN(&assign_node);
    }
    else if (rule.is("EXPORASSIGNREST", ""))
    {
        if (this->get_queue().size() > 0 && this->get_queue_back(false)->get_type() != Node::BLOCK)
            this->get_queue_back()->remove_self_from_parent();

        if (assign_node != nullptr)
        {
            assign_node->transfer_children_to_parent();
            // delete assign_node;
            assign_node->remove_self_from_parent();

            assign_node = nullptr;
        }
    }
    else if (r.get_lhs() == "DEFINITIONASSIGN" || r.get_lhs() == "NONDEFINITIONASSIGN")
    {
        assign_node->set_value(r.get_lead_symbol());

        assign_node = nullptr;
    }

    else if (rule.is("NUMBER", "number"))
    {
        const std::string &number_value = r.get_terminal_substitution(rule.get_lead_symbol());
        this->ast_LITERAL_literal(number_value, Node::NUMBER);
    }
    else if (rule.get_lhs() == "BOOLEAN")
    {
        const std::string &bool_value = rule.get_lead_symbol();
        this->ast_LITERAL_literal(bool_value, Node::BOOLEAN);
    }
    else if (rule.is("STRING", "String"))
    {
        const std::string &string_value = r.get_terminal_substitution("String");
        if (!this->next_string_dtype)
            this->ast_LITERAL_literal(string_value, Node::STRING);
        else
        {
            std::string str_val = string_value;
            StrUtils::trim(str_val, '"', '"');
            this->ast_DATATYPE(str_val);
            this->next_string_dtype = false;
        }
    }
    else if (rule.is("NULL", "None"))
    {
        this->ast_LITERAL_literal("None", Node::NIL);
    }

    else if (rule.is("VARIABLE", "IDENTIFIER"))
    {
        // this->next_identifier_variable = true;
        this->set_next_identifier_variable(true);
    }

    else if (rule.is("STATEMENT", "FUNCTIONDEF") || rule.is("METHOD", "FUNCTIONDEF"))
    {
        helper_ptr = this->ast_FUNCTIONDEF();

        if (rule.is("METHOD", "FUNCTIONDEF"))
        {
            this->set_next_id_type(IDType::METHOD_NAME);
        }
    }
    else if (rule.is("FUNCDEFNAME", "IDENTIFIER"))
    {
        // this->next_id_func_def_name = true;
        // Change only if it is not already set to method name
        if (this->get_next_id_type() != IDType::METHOD_NAME)
            // this->next_id_type = IDType::FUNC_NAME;
            this->set_next_id_type(IDType::FUNC_NAME);
    }
    else if (rule.is("RETURNTYPESPEC", ""))
    {
        // delete this->get_queue_back();
        this->get_queue_back()->remove_self_from_parent();
    }
    else if (rule.is("FUNCTIONBLOCK", "BLOCK"))
    {
        // this->last_body_end_functiondef = true;
        this->set_last_body_end_functiondef(true);
        this->set_next_id_type(IDType::NONE); // Reset the next id type set by the return type
        this->fill_symtable("", IDType::FUNC_BODY);
    }
    else if (rule.is("RETURNSTATEMENT", "return", "RETVALUE"))
    {
        helper_ptr = this->ast_RETURNSTATEMENT();
    }
    else if (rule.is("RETVALUE", ""))
    {
        // ensure that no dangling return value is present if the return is empty
        this->pop(QDIR::BACK);
        if (helper_ptr != nullptr)
            helper_ptr->clear_children();
        helper_ptr = nullptr;
    }
    else if (rule.is("PARAMETERS", "") || rule.is("PARAMETERSREST", ""))
    {
        helper_ptr = nullptr;

        if (rule.is("PARAMETERSREST", ""))
        {
            this->set_next_id_type(IDType::NONE);
        }
    }
    else if (rule.is("PARAMETER", "VARIABLE", ":", "PARAMTYPE"))
    {
        this->ast_PARAMETER(&param_type, helper_ptr);
    }
    else if (rule.is("PARAMTYPE", "TYPE"))
    {
        this->add_to_queue(param_type);
        param_type = nullptr;
    }

    else if (rule.is("INDENTEDBODY", "INDENT", "BODY", "DEDENT"))
    {
        this->increment_body_count();
    }
    else if (rule.is("BODYREST", "") || rule.is("BODY", "pass", "COMMANDSEPARATOR"))
    {
        this->decrement_body_count();
        this->pop(QDIR::BACK); // Pop the body node

        if (this->get_body_count() == 0 && this->get_last_body_end_functiondef())
        {
            this->set_last_body_end_functiondef(false);
            this->set_current_function_symbol_table(nullptr);
        }
    }
    else if (rule.is("VARIABLE", "IDENTIFIER"))
    {
        this->set_next_identifier_variable(true);
    }
    else if (rule.is("OPTIONAL", "|", "TYPENAME"))
    {
        // this->next_datatype_nullable = true;
        this->set_next_datatype_nullable(true);
    }
    else if (rule.get_lhs() == "TYPENAME" || rule.is("OPTIONAL", "") || rule.get_lhs() == "ORDICT")
    {
        std::string type;
        if (rule.is("OPTIONAL", ""))
        {
            type = "None";
        }
        else if (rule.get_lhs() == "ORDICT")
        {
            type = "list";

            if (rule.is("ORDICT", "|", "dict"))
            {
                type += "|dict";
            }
        }

        else
        {
            type = r.get_lead_symbol();
        }

        if (!rule.is("TYPENAME", "STRING"))
            this->ast_DATATYPE(type);
        else
        {
            this->next_string_dtype = true;
        }
    }
    else if (rule.is("COMMAND", "WHILESTATEMENT"))
    {

        this->ast_COMMAND_WHILESTATEMENT();
    }
    else if (rule.is("COMMAND", "IFSTATEMENT"))
    {
        if_nodes.push(this->ast_COMMAND_IFSTATEMENT());
    }
    else if (rule.is("ELSEIFSTATEMENT", "elif", "CONDITIONIFWHILE", ":", "BLOCK"))
    {
        this->ast_ELSEIFSTATEMENT(if_nodes.top());
    }
    else if (rule.is("ELSESTATEMENT", "else", ":", "BLOCK"))
    {
        this->ast_ELSESTATEMENT(if_nodes.top());
        // if_ptr = nullptr;
        if_nodes.pop();
    }
    else if (rule.is("ELSESTATEMENT", ""))
    {
        if_nodes.pop();
    }
    else if (rule.is("GLOBALSTATEMENT", "global", "VARIABLE", "GLOBALSTATEMENTREST"))
    {

        ast_GLOBAL();
        this->set_next_id_type(IDType::GLOBAL);
    }
    else if (rule.is("GLOBALSTATEMENTREST", ",", "VARIABLE", "GLOBALSTATEMENTREST"))
    {
        this->set_next_id_type(IDType::GLOBAL);
    }
    else if (rule.is("GLOBALSTATEMENTREST", ""))
    {
        this->pop(QDIR::BACK);
    }
    else if (rule.is("COMMAND", "TRYCATCHSTATEMENT"))
    {
        try_nodes.push(this->ast_TRYSTATEMENT());
    }
    else if (rule.is("CATCHSTATEMENTLIST", "CATCHSTATEMENT", "CATCHSTATEMENTLISTOPT") ||
             rule.is("CATCHSTATEMENTLISTOPT", "CATCHSTATEMENT", "CATCHSTATEMENTLISTOPT"))
    {
        this->ast_CATCHSTATEMENT(try_nodes.top());
        // this->next_id_type = IDType::DATATYPE;
        this->set_next_id_type(IDType::DATATYPE);
    }
    else if (rule.is("CATCHVAR", ""))
    {
        this->pop(QDIR::BACK);
        // this->next_id_type = IDType::NONE;
        this->set_next_id_type(IDType::NONE);
    }
    else if (rule.is("FINALLYSTATEMENTOPTIONAL", ""))
    {
        try_nodes.pop();
    }
    else if (rule.is("FINALLYSTATEMENT", "finally", ":", "BLOCK"))
    {
        if (try_nodes.empty())
        {
            throw SyntaxError("No try block to attach finally block to");
        }

        this->ast_FINALLYSTATEMENT(try_nodes.top());

        try_nodes.pop();
    }
    else if (rule.is("COMMAND", "RAISESTATEMENT", "COMMANDSEPARATOR"))
    {
        this->ast_THROWSTATEMENT();
    }
    else if (rule.is("COMMAND", "FORSTATEMENT"))
    {
        this->ast_COMMAND_FOREACHLOOP(false);
    }
    else if (rule.is("FORVARS", "VARIABLE", "FORVARSREST"))
    {
        this->set_next_id_type(IDType::FOREACH_KEY);
    }
    else if (rule.is("FORVARSREST", ""))
    {
        this->fill_symtable("", IDType::FOREACH_KEY_TO_VAL);
        // delete this->get_queue_back();
        this->get_queue_back()->remove_self_from_parent();
    }
    else if (rule.is("FORVARSREST", ",", "VARIABLE"))
    {
        this->set_next_id_type(IDType::FOREACH_VARIABLE);
    }
    else if (rule.is("EXPRESSIONFOR", "EXPRESSION"))
    {
        this->set_next_id_type(IDType::FOEACH_ARRAY);
    }
    else if (rule.is("BREAKSTATEMENT", "break") || rule.is("CONTINUESTATEMENT", "continue"))
    {
        this->ast_BREAK_CONTINUE(r.get_lead_symbol());
    }
    else if (rule.is("FUNCTIONCALL", "IDENTIFIER", "(", "ARGUMENTS", ")"))
    {
        this->ast_FUNCTIONCALL();
    }
    else if (rule.is("ARGUMENTSREST", "") || rule.is("ARGUMENTS", ""))
    {
        if (this->get_queue().size() > 0)
        {
            AST_Node *arguments = this->get_queue_back();

            if (rule.is("ARGUMENTSREST", ""))
                arguments->transfer_children_to_parent();

            arguments->remove_self_from_parent();
        }
        // this->pop(QDIR::BACK);
    }

    else if (rule.is("EXPRESSIONARGS", "EXPRESSION"))
    {
        this->ast_FUNCTION_ARGUMENT();
    }
    else if (rule.is("CALL", "(", "ARGUMENTS", ")"))
    {
        this->ast_OBJECT_PROP_CALL();
    }
    else if (rule.is("IMMEDIATEVALUE", "LIST"))
    {
        this->change_value_back("list", Node::ARRAY, false);
    }
    else if (rule.is("LISTELEMENTS", "EXPRESSIONARRAY", "LISTELEMENTSREST") ||
             rule.is("LISTELEMENTSREST", ",", "EXPRESSIONARRAY", "LISTELEMENTSREST"))
    {
        this->ast_ARRAY_ELEMENT();
    }
    else if (rule.is("LISTELEMENTSREST", "") || rule.is("LISTELEMENTS", ""))
    {
        this->pop(QDIR::BACK);
    }

    else if (rule.is("IMMEDIATEVALUE", "DICT"))
    {
        this->change_value_back("dict", Node::DICT, false);
    }
    else if (rule.is("DICTELEMENTS", "DICTELEMENT", "DICTELEMENTSREST") ||
             rule.is("DICTELEMENTSREST", ",", "DICTELEMENT", "DICTELEMENTSREST"))
    {
        this->ast_DICT_ELEMENT();
    }
    else if (rule.is("DICTELEMENTSREST", ""))
    {
        this->pop(QDIR::BACK);
    }
    else if (rule.is("VARREST", "ARRAYACCESSLIST") ||
             rule.is("C", "ARRAYACCESSLIST") ||
             rule.is("ARRAYACCESSLISTREST", "SUBSCRIPT", "ARRAYACCESSLISTREST"))
    {
        if (rule.is("VARREST", "ARRAYACCESSLIST") || rule.is("C", "ARRAYACCESSLIST"))
        {
            this->get_queue_back(false)->set_type(Node::ARRAY_ACCESS);
        }

        this->ast_INDEX();
    }
    else if (rule.is("VARREST", "OBJECTPROPERTYSELECT") ||
             rule.is("OBJECTACCESSREST", "OBJECTPROPERTYSELECT") ||
             rule.is("OBJECTACCESSREST", "C"))
    {
        this->set_next_id_expression(false);
        this->set_next_id_type(IDType::OBJECT_PROPERTY);
    }
    else if (rule.is("OBJECTACCESSREST", ""))
    {
        this->fill_symtable("", IDType::RESET_FOREACH_ARRAY);
    }
    else if (rule.is("TYPEANNOTATION", ":", "TYPE"))
    {
        AST_Node *type_annotation = this->make_tree("TypeAnnotation", Node::DATATYPE);
        if (assign_node == nullptr)
            throw SyntaxError("Type annotation without assignment");

        if (!this->is_ctor_name(current_method_name))
        {
            throw SyntaxError("Type annotation assignment only allowed in constructor");
        }

        // place it in the middle
        assign_node->add_child(type_annotation, 1);
        this->add_to_queue(type_annotation);
        // this->set_next_id_type(IDType::DATATYPE);
    }

    // this->print_queue();
}
