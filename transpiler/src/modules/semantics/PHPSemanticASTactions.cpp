#include "semantics/PHPSemanticASTactions.hpp"
#include <iostream>
#include "utils/StrUtils.hpp"

PHPSemanticASTactions::PHPSemanticASTactions(const std::string &root_value) : SemanticASTactions(root_value),
                                                                              preincrement_decrement(false)

{
}

Language PHPSemanticASTactions::lang() const
{
    return Language::PHP;
}


inline void PHPSemanticASTactions::postfix_operator(const std::string &op)
{
    // Associated with rule EXPRESSION -> EXPRESSION op
    // Changes the value of the front node in the queue to the operator

    AST_Node *operator_node = new AST_Node(op, Node::UN_OP);

    AST_Node *operand = this->get_next_id_expression() ? this->get_queue_back() : this->get_queue_front();

    operand->add_child(operator_node);
}

bool PHPSemanticASTactions::is_assign_op(const std::string &op) const
{

    const std::vector<std::string> assignments = {"=", "+=", "-=", "*=", "/="};

    return VectorUtils::contains(assignments, op);
}

inline bool PHPSemanticASTactions::is_statement_end(const Rule &r) const
{
    // Checks if the rule is a statement end rule
    // A statement end rule is a rule that ends a statement
    // For example, a rule that ends with a semicolon

    return r.get_lhs() == "STATEMENT" || r.key() == "PROGRAM->EOF";
    // return StrUtils::ends_with(r.key(), ";") || r.get_lhs() == "COMMAND";
}

inline void PHPSemanticASTactions::pop_identifier()
{
    // Pops the identifier from the queue
    if (this->get_next_id_expression())
    {
        this->get_queue_back();
    }
    else
    {
        this->get_queue_front();
    }
}

inline void PHPSemanticASTactions::ast_increment_decrement(const std::string &op)
{
    // Associated with rule INCREMENTDECREMENT -> ++ or --
    if (this->preincrement_decrement)
    {
        this->expression_operator_expression(op, false);
        // this->pop_identifier();
        // this->pop(QDIR::BACK);
    }
    else
    {
        this->postfix_operator(op);
    }
}

inline void PHPSemanticASTactions::ast_COMMAND_FORLOOP()
{
    // Associated with rule COMMAND -> FORLOOP
    // Creates new AST node ForLoop
    // Returns the new AST node

    AST_Node *init = new AST_Node("Init", Node::EXPRESSION);
    AST_Node *condition = new AST_Node("Condition", Node::EXPRESSION);
    AST_Node *increment = new AST_Node("Increment", Node::EXPRESSION);
    AST_Node *block = new AST_Node("Block", Node::BLOCK);

    AST_Node *for_loop = this->make_tree("ForStatement", Node::STATEMENT, init, condition, increment, block);

    this->add_tree_node(for_loop, QDIR::BACK);

    this->add_n_to_queue({block, increment, condition, init});
}

inline void PHPSemanticASTactions::ast_ECHO()
{
    AST_Node *arg = new AST_Node("echoarg", Node::EXPRESSION);
    AST_Node *echo_stmt = this->make_tree("echo", Node::STATEMENT, arg);

    this->add_tree_node(echo_stmt, QDIR::BACK);

    this->add_n_to_queue({echo_stmt, arg});
}

inline void PHPSemanticASTactions::ast_ECHO_arg()
{
    AST_Node *arg = new AST_Node("echoarg", Node::EXPRESSION);
    this->append(arg, QDIR::BACK, false, true);
}

std::unordered_set<DataType> PHPSemanticASTactions::types_from_string(const std::string &type_str) const
{
    return DataType::from_string(type_str, Language::PHP);
}

bool PHPSemanticASTactions::is_ctor_name(const std::string &name) const
{
    // Constructor name in PHP is the same as the class name
    return name == "__construct";
}

void PHPSemanticASTactions::ast_handle_param(AST_Node *param)
{
    this->append(param, QDIR::BACK);
}

inline void PHPSemanticASTactions::ast_PARAMETER(AST_Node *params)
{
    // Associated with rule PARAMETERS -> VARIABLE PARAMETERSREST
    // Creates new AST node Parameter
    // Returns the new AST node

    AST_Node *param = new AST_Node("Parameter", Node::VARIABLE);

    params->add_child(param);

    this->add_to_queue(param);
}

inline void PHPSemanticASTactions::perform_semantic_action(const Rule &determinant)
{

    const Rule &rule = determinant;
    // const std::string rule_key = rule.key();
    // std::cout << std::endl;
    // std::cout << "rule key: " << rule_key << std::endl;

    // std::cout << "rule is " << rule.to_string() << "\n\n\n\n"
    //           << std::endl;
    // this->print_queue();

    static AST_Node *helper_ptr = nullptr;
    static std::stack<AST_Node *> if_nodes;
    static std::stack<AST_Node *> try_nodes;
    static AST_Node *block_ptr = nullptr; // Used for class body

    // if (rule_key == "STATEMENT->CLASSDEF")
    if (rule.is("STATEMENT", "CLASSDEF"))
    {
        this->ast_STATEMENT_CLASSDEF();
    }
    // else if (rule_key == "CLASSDEF->class CLASSNAME INHERITANCE CLASSB")
    else if (rule.is("CLASSDEF", "class", "CLASSNAME", "INHERITANCE", "CLASSB"))
    {
        // store inheritance node in helper_ptr
        block_ptr = this->ast_CLASSDEF_CLASSNAME_INHERITANCE_CLASSB(&helper_ptr);
    }
    // else if (rule_key == "CLASSNAME->IDENTIFIER")
    else if (rule.is("CLASSNAME", "IDENTIFIER"))
    {
        // Change only if it is not already inheritance
        IDType next_id = this->get_next_id_type();
        if (next_id != IDType::INHERITANCE && next_id != IDType::DATATYPE)
            // next_id = IDType::CLASS_NAME;
            this->set_next_id_type(IDType::CLASS_NAME);
    }
    // else if (rule_key == "CLASSPROPERTY->DATATYPE VARIABLE ;")
    else if (rule.is("CLASSPROPERTY", "DATATYPE", "VARIABLE", ";"))
    {
        this->set_next_id_type(IDType::CLASS_VARIABLE);
    }
    // else if (rule_key == "IDENTIFIER->identifier")
    else if (rule.is("IDENTIFIER", "identifier"))
    {
        const std::string &id_value = rule.get_terminal_substitution("identifier");
        this->ast_IDENTIFIER_identifier(id_value);
    }
    // else if (rule_key == "INHERITANCE->extends CLASSNAME")
    else if (rule.is("INHERITANCE", "extends", "CLASSNAME"))
    {
        this->ast_INHERITANCE_extends_CLASSNAME();
        helper_ptr = nullptr; // we dont need it anymore
        // this->next_id_type = IDType::INHERITANCE;
        this->set_next_id_type(IDType::INHERITANCE);
    }
    // else if (rule_key == "INHERITANCE->eps")
    else if (rule.is("INHERITANCE", ""))
    {
        this->pop();
        // delete helper_ptr; // since no inheritance, delete the node
        helper_ptr->remove_self_from_parent();
        helper_ptr = nullptr;
    }
    else if (rule.get_lhs() == "ACCESSMODIFIER")
    {
        const std::string &mod = rule.get_lead_symbol();
        this->ast_ACCESSMODIFIER(mod, block_ptr);
    }
    // else if (rule_key == "DATATYPE->? TYPENAME")
    else if (rule.is("DATATYPE", "?", "TYPENAME"))
    {
        // this->next_datatype_nullable = true;
        this->set_next_datatype_nullable(true);
    }
    else if (rule.get_lhs() == "TYPENAME" ||
             rule.is("DATATYPE", "null") ||
             rule.is("RETURNDATATYPE", "void"))
    {
        const std::string &type = rule.get_lead_symbol();
        this->ast_DATATYPE(type);
    }
    // else if (rule_key == "RETURNTYPESPEC->eps")
    else if (rule.is("RETURNTYPESPEC", ""))
    {
        // delete this->get_queue_back();
        AST_Node *return_type = this->get_queue_back();
        return_type->remove_self_from_parent();
        // delete return_type;
    }
    // else if (rule_key == "CLASSBODY->eps")
    else if (rule.is("CLASSBODY", ""))
    {
        // Reset the access specifier
        reset_access_specifier();
        this->set_current_class_symbol_table(nullptr);
        block_ptr = nullptr;
    }

    else if (is_expression_op_expression(rule))
    {
        const std::string &op = rule.get_rhs()[1];

        this->expression_operator_expression(op);
    }
    else if (is_op_expression(rule))
    {
        const std::string &op = rule.get_lead_symbol();
        this->expression_operator_expression(op, false);

        // this->expression_operator_expression("!", false);
    }
    // else if (rule_key == "OPERAND->INCREMENTDECREMENT VARIABLE VARIABLELVALUETRANSFORM")
    else if (rule.is("OPERAND", "INCREMENTDECREMENT", "VARIABLE", "VARIABLELVALUETRANSFORM"))
    {
        this->preincrement_decrement = true;
        // this->next_id_expression = true;
        this->set_next_id_expression(true);

        // this->expression_operator_expression("++", false);
        // this->pop_identifier();
    }
    // else if (rule_key == "EXPRESSION->OPERAND" || rule_key == "EXPRESSIONREST->eps")
    else if (rule.is("EXPRESSION", "OPERAND") || rule.is("EXPRESSIONREST", ""))
    {
        // this->next_id_expression = false;
        this->set_next_id_expression(false);

        if (rule.is("EXPRESSION", "OPERAND") && this->get_queue().size() == 0)
        {
            AST_Node *operand = new AST_Node("Operand", Node::EXPRESSION);
            this->add_tree_node(operand);
            this->add_to_queue(operand);
        }
    }
    // else if (rule_key == "NUMBER->number")
    else if (rule.is("NUMBER", "number"))
    {
        const std::string &number_value = rule.get_terminal_substitution("number");
        this->ast_LITERAL_literal(number_value, Node::NUMBER);
    }
    // else if (rule_key == "BOOLEAN->true")
    else if (rule.get_lhs() == "BOOLEAN")
    {
        const std::string &bool_value = rule.get_lead_symbol();
        this->ast_LITERAL_literal(bool_value, Node::BOOLEAN);
    }
    // else if (rule_key == "STRING->String")
    else if (rule.is("STRING", "String"))
    {
        const std::string &string_value = rule.get_terminal_substitution("String");
        this->ast_LITERAL_literal(string_value, Node::STRING);
    }
    // else if (rule_key == "NULL->null")
    else if (rule.is("NULL", "null"))
    {
        this->ast_LITERAL_literal("null", Node::NIL);
    }

    // else if (rule_key == "VARIABLE->$ IDENTIFIER")
    else if (rule.is("VARIABLE", "$", "IDENTIFIER"))
    {
        // this->next_identifier_variable = true;
        this->set_next_identifier_variable(true);
    }
    // else if (rule_key == "FUNCDEFNAME->IDENTIFIER")
    else if (rule.is("FUNCDEFNAME", "IDENTIFIER"))
    {
        // this->next_id_func_def_name = true;
        // Change only if it is not already set to method name
        if (this->get_next_id_type() != IDType::METHOD_NAME)
            // this->next_id_type = IDType::FUNC_NAME;
            this->set_next_id_type(IDType::FUNC_NAME);
    }
    // else if (rule_key == "OPERAND->VARIABLE VARIABLELVALUETRANSFORM POSTINCDEC")
    else if (rule.is("OPERAND", "VARIABLE", "VARIABLELVALUETRANSFORM", "POSTINCDEC"))
    {
        // this->next_id_expression = true;
        this->set_next_id_expression(true);
        // this->next_id_type = IDType::OPERAND;
    }
    // else if (rule_key == "VARIABLELVALUETRANSFORM->eps")
    else if (rule.is("VARIABLELVALUETRANSFORM", ""))
    {
        // Pop the identifier since there is no transformation
        if (this->preincrement_decrement)
        {
            this->pop(QDIR::BACK);
            this->preincrement_decrement = false;
        }
    }
    // else if (rule_key == "OBJECTACCESSREST->eps")
    else if (rule.is("OBJECTACCESSREST", ""))
    {
        if (this->preincrement_decrement)
        {
            this->pop(QDIR::BACK);
            this->preincrement_decrement = false;
        }
        // this->next_id_expression = false;
    }

    // else if (rule_key == "POSTINCDEC->eps")
    else if (rule.is("POSTINCDEC", ""))
    {
        if (this->get_queue().size() > 0 &&
            this->get_queue_back(false)->get_type() != Node::EXPRESSION && this->get_queue_back(false)->get_type() != Node::BLOCK)
            this->pop(QDIR::BACK);
    }
    // else if (rule_key == "POSTINCDEC->INCREMENTDECREMENT")
    else if (rule.is("POSTINCDEC", "INCREMENTDECREMENT"))
    {
        // this->next_id_expression = true;
        this->set_next_id_expression(true);
    }
    // else if (rule_key == "VARIABLELVALUETRANSFORM->OBJECTPROPERTYSELECT" ||
    //          rule_key == "OBJECTACCESSREST->-> IDENTIFIER CALLACCESSSUBSCRIPT OBJECTACCESSREST")
    else if (rule.is("VARIABLELVALUETRANSFORM", "OBJECTPROPERTYSELECT") ||
             rule.is("OBJECTACCESSREST", "OBJECTPROPERTYSELECT") ||
             rule.is("OBJECTACCESSREST", "CALLACCESSSUBSCRIPT"))
    {
        // this->next_id_expression = false;
        this->set_next_id_expression(false);
        // this->next_id_type = IDType::OBJECT_PROPERTY;
        this->set_next_id_type(IDType::OBJECT_PROPERTY);
    }
    // else if (rule_key == "INCREMENTDECREMENT->++" || rule_key == "INCREMENTDECREMENT->--")
    else if (rule.is("INCREMENTDECREMENT", "++") || rule.is("INCREMENTDECREMENT", "--"))
    {
        // postfix increment
        const std::string &op = rule.get_lead_symbol();
        this->ast_increment_decrement(op);
        // this->postfix_operator(op);
    }
    // else if (rule_key == "COMMAND->WHILESTATEMENT")
    else if (rule.is("COMMAND", "WHILESTATEMENT"))
    {
        this->ast_COMMAND_WHILESTATEMENT();
    }
    // else if (rule_key == "BRACEDBODY->{ BODY }")
    else if (rule.is("BRACEDBODY", "{", "BODY", "}"))
    {
        // this->body_count++;
        this->increment_body_count();
    }
    // else if (rule_key == "BODY->eps")
    else if (rule.is("BODY", ""))
    {
        // QDIR dir = this->next_body_end_functiondef ? QDIR::FRONT : QDIR::BACK;
        // this->body_count--;
        this->decrement_body_count();
        this->pop(QDIR::BACK); // Pop the body node

        if (this->get_body_count() == 0 && this->get_last_body_end_functiondef())
        {
            // this->last_body_end_functiondef = false;
            this->set_last_body_end_functiondef(false);
            this->set_current_function_symbol_table(nullptr);
        }
    }
    // else if (rule_key == "COMMAND->IFSTATEMENT")
    else if (rule.is("COMMAND", "IFSTATEMENT"))
    {
        // if_ptr = this->ast_COMMAND_IFSTATEMENT();
        if_nodes.push(this->ast_COMMAND_IFSTATEMENT());
    }
    // else if (rule_key == "ELSEIFSTATEMENT->else if ( CONDITIONIFWHILE ) BRACEDBODY")
    else if (rule.is("ELSEIFSTATEMENT", "else if", "(", "CONDITIONIFWHILE", ")", "BRACEDBODY"))
    {
        this->ast_ELSEIFSTATEMENT(if_nodes.top());
    }
    // else if (rule_key == "ELSESTATEMENT->eps")
    else if (rule.is("ELSESTATEMENT", ""))
    {
        // this->pop();
        // if_ptr = nullptr;
        if_nodes.pop();
    }
    // else if (rule_key == "ELSESTATEMENT->else BRACEDBODY")
    else if (rule.is("ELSESTATEMENT", "else", "BRACEDBODY"))
    {
        this->ast_ELSESTATEMENT(if_nodes.top());
        // if_ptr = nullptr;
        if_nodes.pop();
    }
    // else if (rule_key == "STATEMENT->FUNCTIONDEF" || rule_key == "METHOD->FUNCTIONDEF")
    else if (rule.is("STATEMENT", "FUNCTIONDEF") || rule.is("METHOD", "FUNCTIONDEF"))
    {
        helper_ptr = this->ast_FUNCTIONDEF();

        if (rule.is("METHOD", "FUNCTIONDEF"))
        {
            // this->next_id_type = IDType::METHOD_NAME;
            this->set_next_id_type(IDType::METHOD_NAME);
        }
    }
    // else if (rule_key == "FUNCTIONBODY->BRACEDBODY")
    else if (rule.is("FUNCTIONBODY", "BRACEDBODY"))
    {
        // this->last_body_end_functiondef = true;
        this->set_last_body_end_functiondef(true);
        this->fill_symtable("", IDType::FUNC_BODY);
    }
    // else if (rule_key == "RETURNSTATEMENT->return RETVALUE")
    else if (rule.is("RETURNSTATEMENT", "return", "RETVALUE"))
    {
        helper_ptr = this->ast_RETURNSTATEMENT();
    }
    // else if (rule_key == "RETVALUE->eps")
    else if (rule.is("RETVALUE", ""))
    {
        // ensure that no dangling return value is present if the return is empty
        this->pop(QDIR::BACK);
        if (helper_ptr != nullptr)
            helper_ptr->clear_children();
        helper_ptr = nullptr;
    }
    // else if (rule_key == "PARAMETERS->eps" || rule_key == "PARAMETERSREST->eps")
    else if (rule.is("PARAMETERS", "") || rule.is("PARAMETERSREST", ""))
    {
        std::cout << "helper ptr has value: " << helper_ptr->get_value() << std::endl;
        const AST_Node *p = helper_ptr->get_parent();
        helper_ptr = nullptr;
    }
    // else if (rule_key == "PARAMETERS->DATATYPE VARIABLE PARAMETERSREST" ||
    //          rule_key == "PARAMETERSREST->, DATATYPE VARIABLE PARAMETERSREST")
    else if (rule.is("PARAMETERS", "PARAMETER", "PARAMETERSREST") ||
             rule.is("PARAMETERSREST", ",", "PARAMETER", "PARAMETERSREST"))
    {
        // this->next_id_parameter = true;
        // this->next_id_type = IDType::PARAMETER;
        this->set_next_id_type(IDType::PARAMETER);
        this->ast_PARAMETER(helper_ptr);
    }
    // else if (rule_key == "GLOBALSTATEMENT->global VARIABLE GLOBALSTATEMENTREST")
    else if (rule.is("GLOBALSTATEMENT", "global", "VARIABLE", "GLOBALSTATEMENTREST"))
    {

        ast_GLOBAL();
        // this->next_id_type = IDType::GLOBAL;
        this->set_next_id_type(IDType::GLOBAL);
    }
    // else if (rule_key == "GLOBALSTATEMENTREST->, VARIABLE GLOBALSTATEMENTREST")
    else if (rule.is("GLOBALSTATEMENTREST", ",", "VARIABLE", "GLOBALSTATEMENTREST"))
    {
        // this->next_id_type = IDType::GLOBAL;
        this->set_next_id_type(IDType::GLOBAL);
    }
    // else if (rule_key == "GLOBALSTATEMENTREST->eps")
    else if (rule.is("GLOBALSTATEMENTREST", ""))
    {
        this->pop(QDIR::BACK);
    }
    // else if (rule_key == "FUNCTIONCALL->IDENTIFIER ( ARGUMENTS )")
    else if (rule.is("FUNCTIONCALL", "IDENTIFIER", "(", "ARGUMENTS", ")"))
    {
        this->ast_FUNCTIONCALL();
    }
    // else if (rule_key == "ARGUMENTSREST->eps" || rule_key == "ARGUMENTS->eps")
    else if (rule.is("ARGUMENTSREST", "") || rule.is("ARGUMENTS", ""))
    {
        AST_Node *arguments = this->get_queue_back();

        // arguments->print();

        if (!rule.is("ARGUMENTS", ""))
            arguments->transfer_children_to_parent();

        // arguments->get_parent()->print();

        // delete arguments;
        arguments->remove_self_from_parent();
        // this->pop(QDIR::BACK);
    }

    // else if (rule_key == "EXPRESSIONARGS->EXPRESSION")
    else if (rule.is("EXPRESSIONARGS", "EXPRESSION"))
    {
        this->ast_FUNCTION_ARGUMENT();
    }
    // else if (rule_key == "COMMAND->TRYCATCHSTATEMENT")
    else if (rule.is("COMMAND", "TRYCATCHSTATEMENT"))
    {
        try_nodes.push(this->ast_TRYSTATEMENT());
    }
    // else if (rule_key == "CATCHSTATEMENTLIST->CATCHSTATEMENT CATCHSTATEMENTLISTOPT" ||
    //          rule_key == "CATCHSTATEMENTLISTOPT->CATCHSTATEMENT CATCHSTATEMENTLISTOPT")
    else if (rule.is("CATCHSTATEMENTLIST", "CATCHSTATEMENT", "CATCHSTATEMENTLISTOPT"))
    {
        std::cout << "executing ast_CATCHSTATEMENTLIST" << std::endl;
        this->ast_CATCHSTATEMENT(try_nodes.top());
        // this->next_id_type = IDType::DATATYPE;
        this->set_next_id_type(IDType::DATATYPE);
    }
    // else if (rule_key == "VAROREPS->eps")
    else if (rule.is("VAROREPS", ""))
    {
        this->pop(QDIR::BACK);
        // this->next_id_type = IDType::NONE;
        this->set_next_id_type(IDType::NONE);
    }
    // else if (rule_key == "CATCHSTATEMENTLISTOPT->eps")
    else if (rule.is("CATCHSTATEMENTLISTOPT", ""))
    {
    }
    // else if (rule_key == "FINALLYSTATEMENTOPTIONAL->eps")
    else if (rule.is("FINALLYSTATEMENTOPTIONAL", ""))
    {
        try_nodes.pop();
    }
    // else if (rule_key == "FINALLYSTATEMENT->finally BRACEDBODY")
    else if (rule.is("FINALLYSTATEMENT", "finally", "BRACEDBODY"))
    {
        if (try_nodes.empty())
        {
            throw SyntaxError("No try block to attach finally block to");
        }

        this->ast_FINALLYSTATEMENT(try_nodes.top());

        try_nodes.pop();
    }
    // else if (rule_key == "COMMAND->THROWSTATEMENT ;")
    else if (rule.is("COMMAND", "THROWSTATEMENT", ";"))
    {
        this->ast_THROWSTATEMENT();
    }
    // else if (rule_key == "ARRAY->INDEXEDARRAY")
    else if (rule.is("ARRAY", "INDEXEDARRAY"))
    {
        this->change_value_back("IndexedArray", Node::ARRAY, false);
    }
    // else if (rule_key == "ARRAY->ASSOCIATIVEARRAY")
    else if (rule.is("ARRAY", "ASSOCIATIVEARRAY"))
    {
        // AST_Node *arr = this->make_tree("AssociativeArray", Node::DICT);

        // this->append(arr, QDIR::BACK, true, true);
        this->change_value_back("AssociativeArray", Node::DICT, false);
    }
    // else if (rule_key == "KEYVALUEPAIRS->KEYVALUEPAIR KEYVALUEPAIRSREST" ||
    //          rule_key == "KEYVALUEPAIRSREST->, KEYVALUEPAIR KEYVALUEPAIRSREST")
    else if (rule.is("KEYVALUEPAIRS", "KEYVALUEPAIR", "KEYVALUEPAIRSREST") ||
             rule.is("KEYVALUEPAIRSREST", ",", "KEYVALUEPAIR", "KEYVALUEPAIRSREST"))
    {
        this->ast_DICT_ELEMENT();
    }
    // else if (rule_key == "KEYVALUEPAIRSREST->eps")
    else if (rule.is("KEYVALUEPAIRSREST", ""))
    {
        this->pop(QDIR::BACK);
    }
    // else if (rule_key == "ARRAYELEMENTS->EXPRESSIONARRAY ARRAYELEMENTSREST" ||
    //          rule_key == "ARRAYELEMENTSREST->, EXPRESSIONARRAY ARRAYELEMENTSREST")
    else if (rule.is("ARRAYELEMENTS", "EXPRESSIONARRAY", "ARRAYELEMENTSREST") ||
             rule.is("ARRAYELEMENTSREST", ",", "EXPRESSIONARRAY", "ARRAYELEMENTSREST"))
    {
        this->ast_ARRAY_ELEMENT();
    }
    // else if (rule_key == "ARRAYELEMENTSREST->eps")
    else if (rule.is("ARRAYELEMENTSREST", ""))
    {
        this->pop(QDIR::BACK);
    }
    // else if (rule_key == "ARRAYELEMENTS->eps" || rule_key == "KEYVALUEPAIRS->eps")
    else if (rule.is("ARRAYELEMENTS", "") || rule.is("KEYVALUEPAIRS", ""))
    {
        this->pop(QDIR::BACK);
    }
    // else if (rule_key == "VARIABLELVALUETRANSFORM->ARRAYACCESSLIST" ||
    //          rule_key == "CALLACCESSSUBSCRIPT->ARRAYACCESSLIST" ||
    //          rule_key == "ARRAYACCESSLISTREST->SUBSCRIPT ARRAYACCESSLISTREST")
    else if (rule.is("VARIABLELVALUETRANSFORM", "ARRAYACCESSLIST") ||
             rule.is("CALLACCESSSUBSCRIPT", "ARRAYACCESSLIST") ||
             rule.is("ARRAYACCESSLISTREST", "SUBSCRIPT", "ARRAYACCESSLISTREST"))
    {
        if (rule.is("VARIABLELVALUETRANSFORM", "ARRAYACCESSLIST") ||
            rule.is("CALLACCESSSUBSCRIPT", "ARRAYACCESSLIST"))
        {
            this->get_queue_back(false)->set_type(Node::ARRAY_ACCESS);
        }

        this->ast_INDEX();
    }
    // else if (rule_key == "FORSTATEMENT->FORLOOP")
    else if (rule.is("FORSTATEMENT", "FORLOOP"))
    {
        this->ast_COMMAND_FORLOOP();
    }
    // else if (rule_key == "INITPART->eps" ||
    //          rule_key == "TESTPART->eps" ||
    //          rule_key == "UPDATEPART->eps")
    else if (rule.is("INITPART", "") ||
             rule.is("TESTPART", "") ||
             rule.is("UPDATEPART", ""))
    {
        this->pop(QDIR::BACK);
    }
    // else if (rule_key == "FORSTATEMENT->FOREACHLOOP")
    else if (rule.is("FORSTATEMENT", "FOREACHLOOP"))
    {
        this->ast_COMMAND_FOREACHLOOP();
    }
    // else if (rule_key == "FOREACHVARIABLESPEC->VARIABLE VARSPEC")
    else if (rule.is("FOREACHVARIABLESPEC", "VARIABLE", "VARSPEC"))
    {
        // this->next_id_type = IDType::FOREACH_KEY;
        this->set_next_id_type(IDType::FOREACH_KEY);
    }
    // else if (rule_key == "VARSPEC->eps")
    else if (rule.is("VARSPEC", ""))
    {
        this->fill_symtable("", IDType::FOREACH_KEY_TO_VAL); // Changes the datatype of the newly added key to value in the symbol table
        // delete this->get_queue_back();
        this->get_queue_back()->remove_self_from_parent();
    }
    // else if (rule_key == "VARSPEC->=> VARIABLE")
    else if (rule.is("VARSPEC", "=>", "VARIABLE"))
    {
        // this->next_id_type = IDType::FOREACH_VARIABLE;
        this->set_next_id_type(IDType::FOREACH_VARIABLE);
    }
    // else if (rule_key == "BREAKSTATEMENT->break" ||
    //          rule_key == "CONTINUESTATEMENT->continue")
    else if (rule.is("BREAKSTATEMENT", "break") ||
             rule.is("CONTINUESTATEMENT", "continue"))
    {
        this->ast_BREAK_CONTINUE(rule.get_lead_symbol());
    }
    // else if (rule_key == "COMMAND->ECHOSTATEMENT ;")
    else if (rule.is("COMMAND", "ECHOSTATEMENT", ";"))
    {

        this->ast_ECHO();
    }
    // else if (rule_key == "ECHOARGUMENTSREST->, EXPRESSIONECHO ECHOARGUMENTSREST")
    else if (rule.is("ECHOARGUMENTSREST", ",", "EXPRESSIONECHO", "ECHOARGUMENTSREST"))
    {
        this->ast_ECHO_arg();
    }
    // else if (rule_key == "ECHOARGUMENTSREST->eps")
    else if (rule.is("ECHOARGUMENTSREST", ""))
    {
        this->pop(QDIR::BACK);
    }
    // else if (rule_key == "CALLACCESSSUBSCRIPT->( ARGUMENTS )")
    else if (rule.is("CALLACCESSSUBSCRIPT", "(", "ARGUMENTS", ")"))
    {
        // AST_Node *args = this->make_tree("Arguments", Node::BLOCK);
        // this->get_queue_back(false)->set_type(Node::FUNCTION_CALL);

        // this->append(args, QDIR::BACK, true, true);
        this->ast_OBJECT_PROP_CALL();
    }

    // this->print_queue();
    // std::cout << std::endl;
}
