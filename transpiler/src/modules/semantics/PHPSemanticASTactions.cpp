#include "semantics/PHPSemanticASTactions.hpp"
#include <iostream>
#include "utils/StrUtils.hpp"

PHPSemanticASTactions::PHPSemanticASTactions(const std::string &root_value) : SemanticASTactions(root_value),
                                                                              preincrement_decrement(false)

{
}

inline void PHPSemanticASTactions::postfix_operator(const std::string &op)
{
    // Associated with rule EXPRESSION -> EXPRESSION op
    // Changes the value of the front node in the queue to the operator

    AST_Node *operator_node = new AST_Node(op, Node::UN_OP);

    AST_Node *operand = this->get_next_id_expression() ? this->get_queue_back() : this->get_queue_front();

    operand->add_child(operator_node);
}

// inline void PHPSemanticASTactions::object_property(const std::string &prop_name)
// {
//     // Associated with rule OBJECTPROPERTYSELECT->-> IDENTIFIER
//     // Changes the value of the front node in the queue to the property name

//     AST_Node *property = new AST_Node(prop_name, Node::IDENTIFIER);

//     AST_Node *object = this->get_queue_back();

//     object->add_child(property);

//     this->add_to_queue(property);
// }

// inline bool PHPSemanticASTactions::is_expression_op_expression(const Rule &r)
// {
//     // Checks if the rule is of the form EXPRESSION -> EXPRESSION op EXPRESSION
//     // or EXPRESSION -> EXPRESSION op

//     const std::vector<std::string> &rhs = r.get_rhs();
//     const std::string &lhs = r.get_lhs();

//     return rhs.size() == 3 && rhs[0] == "EXPRESSION" && rhs[2] == "EXPRESSION" && lhs == "EXPRESSION";
// }

// inline bool PHPSemanticASTactions::is_op_expression(const Rule &r)
// {
//     // Checks if the rule is of the form EXPRESSION -> EXPRESSION op

//     const std::vector<std::string> &rhs = r.get_rhs();
//     const std::string &lhs = r.get_lhs();

//     return rhs.size() == 2 && rhs[1] == "EXPRESSION" && lhs == "EXPRESSION";
// }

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

// ------------------- AST actions -------------------

// inline AST_Node *PHPSemanticASTactions::ast_CLASSDEF_CLASSNAME_INHERITANCE_CLASSB(AST_Node **inheritance_node)
// {
//     // Associated with rule CLASSDEF -> class CLASSNAME INHERITANCE CLASSB

//     AST_Node *classdef = this->get_queue_front();

//     AST_Node *className = new AST_Node("ClassName", Node::IDENTIFIER);     // this node is temporary
//     AST_Node *inheritance = new AST_Node("Inheritance", Node::IDENTIFIER); // this node is temporary
//     if (inheritance_node != nullptr)
//         *inheritance_node = inheritance;
//     AST_Node *classb = new AST_Node("ClassBody", Node::BLOCK); // this node is permanent

//     // Append the temporary nodes to the classdef node
//     std::vector<AST_Node *> children = {className, inheritance, classb};
//     classdef->add_children(children);

//     this->add_n_to_queue({className, inheritance}); // Add the new nodes to the queue

//     return classb;
// }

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

// inline void PHPSemanticASTactions::ast_EXPRESSION_eq_EXPRESSION()
// {
//     // Associated with rule EXPRESSION = EXPRESSION

//     this->expression_operator_expression("=");
// }

// inline void PHPSemanticASTactions::ast_EXPRESSION_plus_EXPRESSION()
// {
//     // Associated with rule EXPRESSION -> EXPRESSION + EXPRESSION

//     this->expression_operator_expression("+");
// }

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

// inline AST_Node *PHPSemanticASTactions::ast_FUNCTIONDEF()
// {
//     // Associated with rule STATEMENT -> FUNCTIONDEF
//     // Creates new AST node FunctionDef
//     // Returns params node

//     AST_Node *functionName = new AST_Node("FunctionName", Node::IDENTIFIER);
//     AST_Node *params = new AST_Node("Parameters", Node::FUNCTION_PARAMS);
//     AST_Node *return_type = new AST_Node("ReturnType", Node::DATATYPE);
//     AST_Node *functionBody = new AST_Node("FunctionBody", Node::BLOCK);
//     AST_Node *functiondef = this->make_tree("FunctionDef", Node::FUNCTION, functionName, params, return_type, functionBody);

//     // Append it to the root or class
//     if (this->get_queue().empty() || this->get_queue_back(false)->get_type() != Node::ACCESS_MODIFIER)
//     {
//         this->get_ast().insert_root_child(functiondef);
//     }
//     else
//     {
//         // its a method
//         functiondef->set_type(Node::METHOD);
//         this->add_class_member(functiondef);
//     }

//     this->add_n_to_queue({functionName, functionBody, return_type});

//     return params;
// }

// inline AST_Node *PHPSemanticASTactions::ast_RETURNSTATEMENT()
// {
//     // Associated with rule RETURNSTATEMENT -> return RETVALUE
//     // Creates new AST node ReturnStatement
//     // Returns the new AST node

//     AST_Node *retValue = new AST_Node("ReturnValue", Node::EXPRESSION);
//     AST_Node *returnStmt = this->make_tree("return", Node::STATEMENT, retValue);

//     this->add_tree_node(returnStmt, QDIR::BACK);
//     this->add_to_queue(retValue);

//     return returnStmt;
// }

// inline void PHPSemanticASTactions::ast_PARAMETER(AST_Node *params)
// {
//     // Associated with rule PARAMETERS -> VARIABLE PARAMETERSREST
//     // Creates new AST node Parameter
//     // Returns the new AST node

//     AST_Node *param = new AST_Node("Parameter", Node::VARIABLE);

//     params->add_child(param);

//     this->add_to_queue(param);
// }

std::unordered_set<DataType> PHPSemanticASTactions::types_from_string(const std::string &type_str) const
{
    return DataType::from_string(type_str, Language::PHP);
}

void PHPSemanticASTactions::ast_handle_param(AST_Node *param)
{
    this->append(param, QDIR::BACK);
}

// inline void PHPSemanticASTactions::ast_DATATYPE(const std::string &type_str)
// {
//     std::string typeN = type_str;
//     if (this->get_next_datatype_nullable())
//     {
//         typeN = "?" + typeN;
//     }

//     // this->append_no_pop(typeN, Node::DATATYPE, QDIR::BACK, true);
//     if (type_str == "CLASSNAME")
//     {
//         // this->next_id_type = IDType::DATATYPE;
//         this->set_next_id_type(IDType::DATATYPE);
//     }
//     else
//     {
//         std::cout << "this->next_id_type: " << static_cast<int>(this->get_next_id_type()) << std::endl;
//         const AST_Node *back = this->get_queue_back(false);
//         bool is_param = back->get_value() == "Parameter";
//         if (back != nullptr && (back->get_type() == Node::DATATYPE || is_param))
//         {
//             this->change_value_back(typeN, Node::DATATYPE, !is_param);
//         }
//         else
//         {

//             this->add_class_member(typeN, Node::DATATYPE, false);
//         }

//         this->fill_symtable(typeN, IDType::DATATYPE);
//         // this->next_datatype_nullable = false;
//         this->set_next_datatype_nullable(false);
//     }
// }

inline void PHPSemanticASTactions::perform_semantic_action(const Rule &determinant)
{

    const Rule &rule = determinant;
    const std::string rule_key = rule.key();
    // std::cout << std::endl;
    // this->print_queue();
    // std::cout << "rule key: " << rule_key << std::endl;
    static AST_Node *helper_ptr = nullptr;
    static std::stack<AST_Node *> if_nodes;
    static std::stack<AST_Node *> try_nodes;
    static AST_Node *block_ptr = nullptr; // Used for class body

    if (rule.get_lhs() == "STATEMENT" || rule.get_lhs() == "SINGLELINESTATEMENT" || rule_key == "PROGRAM->EOF")
    {
        // this->validate_and_fill_assign_nodes();
    }

    if (rule_key == "STATEMENT->CLASSDEF")
    {
        this->ast_STATEMENT_CLASSDEF();
    }
    else if (rule_key == "CLASSDEF->class CLASSNAME INHERITANCE CLASSB")
    {
        // store inheritance node in helper_ptr
        block_ptr = this->ast_CLASSDEF_CLASSNAME_INHERITANCE_CLASSB(&helper_ptr);
    }
    else if (rule_key == "CLASSNAME->IDENTIFIER")
    {
        // this->ast_CLASSNAME_IDENTIFIER();
        // this->next_id_class_def_name = true;
        // Change only if it is not already inheritance
        IDType next_id = this->get_next_id_type();
        if (next_id != IDType::INHERITANCE && next_id != IDType::DATATYPE)
            // next_id = IDType::CLASS_NAME;
            this->set_next_id_type(IDType::CLASS_NAME);
    }
    else if (rule_key == "CLASSPROPERTY->DATATYPE VARIABLE ;")
    {
        // this->next_id_class_member = true;
        // this->next_id_type = IDType::CLASS_VARIABLE;
        this->set_next_id_type(IDType::CLASS_VARIABLE);
    }
    else if (rule_key == "IDENTIFIER->identifier")
    {
        const std::string &id_value = rule.get_terminal_substitution("identifier");
        this->ast_IDENTIFIER_identifier(id_value);
        if (this->preincrement_decrement)
        {
            // this->pop_identifier();
            // this->preincrement_decrement = false;
        }
    }
    else if (rule_key == "INHERITANCE->extends CLASSNAME")
    {
        this->ast_INHERITANCE_extends_CLASSNAME();
        helper_ptr = nullptr; // we dont need it anymore
        // this->next_id_type = IDType::INHERITANCE;
        this->set_next_id_type(IDType::INHERITANCE);
    }
    else if (rule_key == "INHERITANCE->eps")
    {
        this->pop();
        // delete helper_ptr; // since no inheritance, delete the node
        helper_ptr->remove_self_from_parent();
        helper_ptr = nullptr;
    }
    else if (rule.get_lhs() == "ACCESSMODIFIER")
    {
        const std::string &mod = rule.get_rhs()[0];
        this->ast_ACCESSMODIFIER(mod, block_ptr);
    }
    else if (rule_key == "DATATYPE->? TYPENAME")
    {
        // this->next_datatype_nullable = true;
        this->set_next_datatype_nullable(true);
    }
    else if (rule.get_lhs() == "TYPENAME" || rule_key == "DATATYPE->null" || rule_key == "RETURNDATATYPE->void")
    {
        const std::string &type = rule.get_rhs()[0];
        this->ast_DATATYPE(type);
    }
    else if (rule_key == "RETURNTYPESPEC->eps")
    {
        // delete this->get_queue_back();
        AST_Node *return_type = this->get_queue_back();
        return_type->remove_self_from_parent();
        // delete return_type;
    }
    else if (rule_key == "CLASSBODY->eps")
    {
        // Reset the access specifier
        reset_access_specifier();
        // this->current_class_symbol_table->print();
        // this->current_class_symbol_table = nullptr;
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
        const std::string &op = rule.get_rhs()[0];
        this->expression_operator_expression(op, false);

        // this->expression_operator_expression("!", false);
    }
    else if (rule_key == "OPERAND->INCREMENTDECREMENT VARIABLE VARIABLELVALUETRANSFORM")
    {
        this->preincrement_decrement = true;
        // this->next_id_expression = true;
        this->set_next_id_expression(true);

        // this->expression_operator_expression("++", false);
        // this->pop_identifier();
    }
    else if (rule_key == "EXPRESSION->OPERAND" || rule_key == "EXPRESSIONREST->eps")
    {
        // this->next_id_expression = false;
        this->set_next_id_expression(false);

        // if (rule_key == "EXPRESSIONREST->eps" && this->preincrement_decrement)
        // {
        //     this->pop(QDIR::BACK);
        //     this->preincrement_decrement = false;
        // }
        if (rule_key == "EXPRESSION->OPERAND" && this->get_queue().size() == 0)
        {
            AST_Node *operand = new AST_Node("Operand", Node::EXPRESSION);
            this->add_tree_node(operand);
            this->add_to_queue(operand);
        }
    }
    else if (rule_key == "NUMBER->number")
    {
        const std::string &number_value = rule.get_terminal_substitution("number");
        this->ast_LITERAL_literal(number_value, Node::NUMBER);
    }
    else if (rule_key == "BOOLEAN->true")
    {
        this->ast_LITERAL_literal("true", Node::BOOLEAN);
    }
    else if (rule_key == "BOOLEAN->false")
    {
        this->ast_LITERAL_literal("false", Node::BOOLEAN);
    }
    else if (rule_key == "STRING->String")
    {
        const std::string &string_value = rule.get_terminal_substitution("String");
        this->ast_LITERAL_literal(string_value, Node::STRING);
    }
    else if (rule_key == "NULL->null")
    {
        this->ast_LITERAL_literal("null", Node::NIL);
    }

    else if (rule_key == "VARIABLE->$ IDENTIFIER")
    {
        // this->next_identifier_variable = true;
        this->set_next_identifier_variable(true);
    }
    else if (rule_key == "FUNCDEFNAME->IDENTIFIER")
    {
        // this->next_id_func_def_name = true;
        // Change only if it is not already set to method name
        if (this->get_next_id_type() != IDType::METHOD_NAME)
            // this->next_id_type = IDType::FUNC_NAME;
            this->set_next_id_type(IDType::FUNC_NAME);
    }
    else if (rule_key == "OPERAND->VARIABLE VARIABLELVALUETRANSFORM POSTINCDEC")
    {
        // this->next_id_expression = true;
        this->set_next_id_expression(true);
        // this->next_id_type = IDType::OPERAND;
    }
    else if (rule_key == "VARIABLELVALUETRANSFORM->eps")
    {
        // Pop the identifier since there is no transformation
        // this->pop_identifier();
        if (this->preincrement_decrement)
        {
            this->pop(QDIR::BACK);
            this->preincrement_decrement = false;
        }
    }
    else if (rule_key == "OBJECTACCESSREST->eps")
    {
        if (this->preincrement_decrement)
        {
            this->pop(QDIR::BACK);
            this->preincrement_decrement = false;
        }
        // this->next_id_expression = false;
    }

    else if (rule_key == "POSTINCDEC->eps")
    {
        if (this->get_queue().size() > 0 &&
            this->get_queue_back(false)->get_type() != Node::EXPRESSION)
            this->pop(QDIR::BACK);
    }
    else if (rule_key == "POSTINCDEC->INCREMENTDECREMENT")
    {
        // this->next_id_expression = true;
        this->set_next_id_expression(true);
    }
    // else if (rule_key == "OBJECTACCESSREST->eps")
    // {
    //     // if (this->preincrement_decrement)
    //     // {
    //     //     this->pop(QDIR::BACK);
    //     //     this->preincrement_decrement = false;
    //     // }
    // }
    else if (rule_key == "VARIABLELVALUETRANSFORM->OBJECTPROPERTYSELECT" || rule_key == "OBJECTACCESSREST->-> IDENTIFIER CALLORACCESS OBJECTACCESSREST")
    {
        // this->next_id_expression = false;
        this->set_next_id_expression(false);
        // this->next_id_type = IDType::OBJECT_PROPERTY;
        this->set_next_id_type(IDType::OBJECT_PROPERTY);
    }
    else if (rule_key == "INCREMENTDECREMENT->++" || rule_key == "INCREMENTDECREMENT->--")
    {
        // postfix increment
        const std::string &op = rule.get_rhs()[0];
        this->ast_increment_decrement(op);
        // this->postfix_operator(op);
    }
    else if (rule_key == "COMMAND->WHILESTATEMENT")
    {
        this->ast_COMMAND_WHILESTATEMENT();
    }
    else if (rule_key == "BRACEDBODY->{ BODY }")
    {
        // this->body_count++;
        this->increment_body_count();
    }
    else if (rule_key == "BODY->eps")
    {
        // QDIR dir = this->next_body_end_functiondef ? QDIR::FRONT : QDIR::BACK;
        // this->body_count--;
        this->decrement_body_count();
        this->pop(QDIR::BACK); // Pop the body node

        if (this->get_body_count() == 0 && this->get_last_body_end_functiondef())
        {
            // this->last_body_end_functiondef = false;
            this->set_last_body_end_functiondef(false);
            // this->validate_and_fill_assign_nodes();
            // this->current_function_symbol_table->print();
            // this->current_function_symbol_table = nullptr;
            this->set_current_function_symbol_table(nullptr);
        }
    }
    else if (rule_key == "COMMAND->IFSTATEMENT")
    {
        // if_ptr = this->ast_COMMAND_IFSTATEMENT();
        if_nodes.push(this->ast_COMMAND_IFSTATEMENT());
    }
    else if (rule_key == "ELSEIFSTATEMENT->else if ( CONDITIONIFWHILE ) BRACEDBODY")
    {
        this->ast_ELSEIFSTATEMENT(if_nodes.top());
    }
    else if (/*rule_key == "ELSEIFSTATEMENT->eps" ||*/ rule_key == "ELSESTATEMENT->eps")
    {
        // this->pop();
        // if_ptr = nullptr;
        if_nodes.pop();
    }
    else if (rule_key == "ELSESTATEMENT->else BRACEDBODY")
    {
        this->ast_ELSESTATEMENT(if_nodes.top());
        // if_ptr = nullptr;
        if_nodes.pop();
    }
    else if (rule_key == "STATEMENT->FUNCTIONDEF" || rule_key == "METHOD->FUNCTIONDEF")
    {
        helper_ptr = this->ast_FUNCTIONDEF();

        if (rule_key == "METHOD->FUNCTIONDEF")
        {
            // this->next_id_type = IDType::METHOD_NAME;
            this->set_next_id_type(IDType::METHOD_NAME);
        }
    }
    else if (rule_key == "FUNCTIONBODY->BRACEDBODY")
    {
        // this->last_body_end_functiondef = true;
        this->set_last_body_end_functiondef(true);
    }
    else if (rule_key == "RETURNSTATEMENT->return RETVALUE")
    {
        helper_ptr = this->ast_RETURNSTATEMENT();
    }
    else if (rule_key == "RETVALUE->eps")
    {
        // ensure that no dangling return value is present if the return is empty
        this->pop(QDIR::BACK);
        if (helper_ptr != nullptr)
            helper_ptr->clear_children();
        helper_ptr = nullptr;
    }
    else if (rule_key == "PARAMETERS->eps" || rule_key == "PARAMETERSREST->eps")
    {
        std::cout << "helper ptr has value: " << helper_ptr->get_value() << std::endl;
        const AST_Node *p = helper_ptr->get_parent();
        helper_ptr = nullptr;
        p->print();
    }
    else if (rule_key == "PARAMETERS->DATATYPE VARIABLE PARAMETERSREST" ||
             rule_key == "PARAMETERSREST->, DATATYPE VARIABLE PARAMETERSREST")
    {
        // this->next_id_parameter = true;
        // this->next_id_type = IDType::PARAMETER;
        this->set_next_id_type(IDType::PARAMETER);
        this->ast_PARAMETER(helper_ptr);
    }
    else if (rule_key == "GLOBALSTATEMENT->global VARIABLE GLOBALSTATEMENTREST")
    {

        ast_GLOBAL();
        // this->next_id_type = IDType::GLOBAL;
        this->set_next_id_type(IDType::GLOBAL);
    }
    else if (rule_key == "GLOBALSTATEMENTREST->, VARIABLE GLOBALSTATEMENTREST")
    {
        // this->next_id_type = IDType::GLOBAL;
        this->set_next_id_type(IDType::GLOBAL);
    }
    else if (rule_key == "GLOBALSTATEMENTREST->eps")
    {
        this->pop(QDIR::BACK);
    }
    else if (rule_key == "FUNCTIONCALL->IDENTIFIER ( ARGUMENTS )")
    {
        this->ast_FUNCTIONCALL();
    }
    else if (rule_key == "ARGUMENTSREST->eps" || rule_key == "ARGUMENTS->eps")
    {
        AST_Node *arguments = this->get_queue_back();

        // arguments->print();

        if (rule_key != "ARGUMENTS->eps")
            arguments->transfer_children_to_parent();

        // arguments->get_parent()->print();

        // delete arguments;
        arguments->remove_self_from_parent();
        // this->pop(QDIR::BACK);
    }

    else if (rule_key == "EXPRESSIONARGS->EXPRESSION")
    {
        this->ast_FUNCTION_ARGUMENT();
    }
    else if (rule_key == "COMMAND->TRYCATCHSTATEMENT")
    {
        try_nodes.push(this->ast_TRYSTATEMENT());
    }
    else if (rule_key == "CATCHSTATEMENTLIST->CATCHSTATEMENT CATCHSTATEMENTLISTOPT" ||
             rule_key == "CATCHSTATEMENTLISTOPT->CATCHSTATEMENT CATCHSTATEMENTLISTOPT")
    {
        this->ast_CATCHSTATEMENT(try_nodes.top());
        // this->next_id_type = IDType::DATATYPE;
        this->set_next_id_type(IDType::DATATYPE);
    }
    else if (rule_key == "VAROREPS->eps")
    {
        this->pop(QDIR::BACK);
        // this->next_id_type = IDType::NONE;
        this->set_next_id_type(IDType::NONE);
    }
    else if (rule_key == "CATCHSTATEMENTLISTOPT->eps")
    {
    }
    else if (rule_key == "FINALLYSTATEMENTOPTIONAL->eps")
    {
        try_nodes.pop();
    }
    else if (rule_key == "FINALLYSTATEMENT->finally BRACEDBODY")
    {
        if (try_nodes.empty())
        {
            throw std::runtime_error("No try block to attach finally block to");
        }

        this->ast_FINALLYSTATEMENT(try_nodes.top());

        try_nodes.pop();
    }
    else if (rule_key == "COMMAND->THROWSTATEMENT ;")
    {
        this->ast_THROWSTATEMENT();
    }
    else if (rule_key == "ARRAY->INDEXEDARRAY")
    {
        // AST_Node *indexed_arr = this->make_tree("IndexedArray", Node::ARRAY);

        // this->add_tree_node(indexed_arr, QDIR::BACK);

        // this->add_to_queue(indexed_arr);
        this->change_value_back("IndexedArray", Node::ARRAY, false);
    }
    else if (rule_key == "ARRAY->ASSOCIATIVEARRAY")
    {
        // AST_Node *arr = this->make_tree("AssociativeArray", Node::DICT);

        // this->append(arr, QDIR::BACK, true, true);
        this->change_value_back("AssociativeArray", Node::DICT, false);
    }
    else if (rule_key == "KEYVALUEPAIRS->KEYVALUEPAIR KEYVALUEPAIRSREST" ||
             rule_key == "KEYVALUEPAIRSREST->, KEYVALUEPAIR KEYVALUEPAIRSREST")
    {
        this->ast_DICT_ELEMENT();
    }
    else if (rule_key == "KEYVALUEPAIRSREST->eps")
    {
        this->pop(QDIR::BACK);
    }
    else if (rule_key == "ARRAYELEMENTS->EXPRESSIONARRAY ARRAYELEMENTSREST" ||
             rule_key == "ARRAYELEMENTSREST->, EXPRESSIONARRAY ARRAYELEMENTSREST")
    {
        this->ast_ARRAY_ELEMENT();
    }
    else if (rule_key == "ARRAYELEMENTSREST->eps")
    {
        this->pop(QDIR::BACK);
    }
    else if (rule_key == "ARRAYELEMENTS->eps" || rule_key == "KEYVALUEPAIRS->eps")
    {
        this->pop(QDIR::BACK);
    }
    else if (rule_key == "VARIABLELVALUETRANSFORM->ARRAYACCESSLIST" ||
             rule_key == "CALLORACCESS->ARRAYACCESSLIST" ||
             rule_key == "ARRAYACCESSLISTREST->SUBSCRIPT ARRAYACCESSLISTREST")
    {
        if (rule_key == "VARIABLELVALUETRANSFORM->ARRAYACCESSLIST" ||
            rule_key == "CALLORACCESS->ARRAYACCESSLIST")
        {
            this->get_queue_back(false)->set_type(Node::ARRAY_ACCESS);
        }

        this->ast_INDEX();
    }
    // else if (rule_key == "EXPRESSION->new EXPRESSION")
    // {
    //     this->expression_operator_expression("new", false);
    // }
    else if (rule_key == "FORSTATEMENT->FORLOOP")
    {
        this->ast_COMMAND_FORLOOP();
    }
    else if (rule_key == "INITPART->eps" || rule_key == "TESTPART->eps" || rule_key == "UPDATEPART->eps")
    {
        this->pop(QDIR::BACK);
    }
    else if (rule_key == "FORSTATEMENT->FOREACHLOOP")
    {
        this->ast_COMMAND_FOREACHLOOP();
    }
    else if (rule_key == "FOREACHVARIABLESPEC->VARIABLE VARSPEC")
    {
        // this->next_id_type = IDType::FOREACH_KEY;
        this->set_next_id_type(IDType::FOREACH_KEY);
    }
    else if (rule_key == "VARSPEC->eps")
    {
        this->fill_symtable("", IDType::FOREACH_KEY_TO_VAL); // Changes the datatype of the newly added key to value in the symbol table
        // delete this->get_queue_back();
        this->get_queue_back()->remove_self_from_parent();
    }
    else if (rule_key == "VARSPEC->=> VARIABLE")
    {
        // this->next_id_type = IDType::FOREACH_VARIABLE;
        this->set_next_id_type(IDType::FOREACH_VARIABLE);
    }
    else if (rule_key == "BREAKSTATEMENT->break" || rule_key == "CONTINUESTATEMENT->continue")
    {
        this->ast_BREAK_CONTINUE(rule.get_rhs()[0]);
    }
    else if (rule_key == "COMMAND->ECHOSTATEMENT ;")
    {

        AST_Node *arg = new AST_Node("echoarg", Node::EXPRESSION);
        AST_Node *echo_stmt = this->make_tree("echo", Node::STATEMENT, arg);

        this->add_tree_node(echo_stmt, QDIR::BACK);

        this->add_n_to_queue({echo_stmt, arg});
    }
    else if (rule_key == "ECHOARGUMENTSREST->, EXPRESSIONECHO ECHOARGUMENTSREST")
    {
        AST_Node *arg = new AST_Node("echoarg", Node::EXPRESSION);
        this->append(arg, QDIR::BACK, false, true);
    }
    else if (rule_key == "ECHOARGUMENTSREST->eps")
    {
        this->pop();
    }
    else if (rule_key == "CALLORACCESS->( ARGUMENTS )")
    {
        AST_Node *args = this->make_tree("Arguments", Node::BLOCK);
        this->get_queue_back(false)->set_type(Node::FUNCTION_CALL);

        this->append(args, QDIR::BACK, true, true);
    }

    // this->print_queue();
    // std::cout << std::endl;
}
