#include "semantics/PHPSemanticASTactions.hpp"
#include <iostream>
#include "utils/StrUtils.hpp"

PHPSemanticASTactions::PHPSemanticASTactions(const std::string &root_value) : SemanticASTactions(root_value),
                                                                              preincrement_decrement(false),
                                                                              next_identifier_variable(false),
                                                                              next_id_expression(false),
                                                                              next_datatype_nullable(false),
                                                                              next_id_type(IDType::NONE),
                                                                              body_count(0),
                                                                              last_body_end_functiondef(false)

{
}

inline void PHPSemanticASTactions::expression_operator_expression(const std::string &op, bool is_binary)
{
    // Associated with rule EXPRESSION -> EXPRESSION op EXPRESSION
    // Changes the value of the front node in the queue to the operator

    Node t = is_binary ? Node::BIN_OP : Node::UN_OP;

    if (this->is_assign_op(op))
    {
        t = Node::ASSIGN;
    }

    AST_Node *operator_node = new AST_Node(op, t);

    AST_Node *expression1 = new AST_Node("Expression1", Node::EXPRESSION);
    AST_Node *expression2 = is_binary ? new AST_Node("Expression2", Node::EXPRESSION) : nullptr;

    std::vector<AST_Node *> children = {expression1};
    if (is_binary)
    {
        children.push_back(expression2);
    }

    operator_node->add_children(children);

    this->add_tree_node(operator_node, PHPSemanticASTactions::QDIR::BACK);

    this->add_n_to_queue(children);
}

inline void PHPSemanticASTactions::postfix_operator(const std::string &op)
{
    // Associated with rule EXPRESSION -> EXPRESSION op
    // Changes the value of the front node in the queue to the operator

    AST_Node *operator_node = new AST_Node(op, Node::UN_OP);

    AST_Node *operand = this->next_id_expression ? this->get_queue_back() : this->get_queue_front();

    operand->add_child(operator_node);
}

inline void PHPSemanticASTactions::object_property(const std::string &prop_name)
{
    // Associated with rule OBJECTPROPERTYSELECT->-> IDENTIFIER
    // Changes the value of the front node in the queue to the property name

    AST_Node *property = new AST_Node(prop_name, Node::IDENTIFIER);

    AST_Node *object = this->get_queue_back();

    object->add_child(property);

    this->add_to_queue(property);
}

inline bool PHPSemanticASTactions::is_expression_op_expression(const Rule &r)
{
    // Checks if the rule is of the form EXPRESSION -> EXPRESSION op EXPRESSION
    // or EXPRESSION -> EXPRESSION op

    const std::vector<std::string> &rhs = r.get_rhs();
    const std::string &lhs = r.get_lhs();

    return rhs.size() == 3 && rhs[0] == "EXPRESSION" && rhs[2] == "EXPRESSION" && lhs == "EXPRESSION";
}

inline bool PHPSemanticASTactions::is_op_expression(const Rule &r)
{
    // Checks if the rule is of the form EXPRESSION -> EXPRESSION op

    const std::vector<std::string> &rhs = r.get_rhs();
    const std::string &lhs = r.get_lhs();

    return rhs.size() == 2 && rhs[1] == "EXPRESSION" && lhs == "EXPRESSION";
}

inline bool PHPSemanticASTactions::is_assign_op(const std::string &op)
{

    const std::vector<std::string> assignments = {"=", "+=", "-=", "*=", "/="};

    return VectorUtils::contains(assignments, op);
}

// Note: If appending, does POP only if it is not a block
inline void PHPSemanticASTactions::append_or_override(const std::string &val, Node type, QDIR dir, bool add_to_q)
{
    bool q_empty = this->get_queue().empty();

    if (q_empty || this->get_from_queue(dir, false)->get_type() == Node::BLOCK)
    {
        // Q is empty or the top node is a block -> append
        AST_Node *new_node = new AST_Node(val, type);
        this->add_tree_node(new_node, dir);

        if (add_to_q)
            this->add_to_queue(new_node);
    }
    else
    {
        // Change the value of the top node
        this->change_value(val, type, dir, false);
    }
}

// Note: Does NOT pop ever, always appends
inline void PHPSemanticASTactions::append(AST_Node *node, QDIR dir, bool pop, bool add_to_q)
{

    AST_Node *top = this->get_from_queue(dir, pop);

    if (top == nullptr)
    {
        // Appending to root
        this->get_ast().insert_root_child(node);
    }
    else
    {
        top->add_child(node);
    }

    if (add_to_q)
        this->add_to_queue(node);
}

inline void PHPSemanticASTactions::add_class_member(const std::string &val, Node type, bool pop, bool add_to_q)
{
    // AST_Node *access_mod = this->get_queue_back();
    // AST_Node *class_member = new AST_Node(val, type);
    // access_mod->add_child(class_member);

    // if (add_to_q)
    // {
    //     this->add_to_queue(class_member);
    // }
    this->add_class_member(new AST_Node(val, type), pop, add_to_q);
}

inline void PHPSemanticASTactions::add_class_member(AST_Node *member, bool pop, bool add_to_q)
{
    AST_Node *access_mod = this->get_queue_back(pop);
    access_mod->add_child(member);

    if (add_to_q)
    {
        this->add_to_queue(member);
    }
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

inline void PHPSemanticASTactions::ast_LITERAL_literal(const std::string &literal_value, Node literal_type)
{
    // Associated with rule LITERAL -> literal
    // Changes the value of the front node in the queue to the literal

    this->change_value_back(literal_value, literal_type);
}

inline void PHPSemanticASTactions::ast_STATEMENT_CLASSDEF()
{
    // Creates new AST node ClassDef
    // Associated with rule STATEMENT -> CLASSDEF
    // Returns the new AST node

    // Update the AST in place

    AST_Node *classdef = new AST_Node("ClassDef", Node::CLASSDEF);

    // Append it to the root
    this->get_ast().insert_root_child(classdef);

    this->add_to_queue(classdef);
}

inline AST_Node *PHPSemanticASTactions::ast_CLASSDEF_CLASSNAME_INHERITANCE_CLASSB(AST_Node **inheritance_node)
{
    // Associated with rule CLASSDEF -> class CLASSNAME INHERITANCE CLASSB

    AST_Node *classdef = this->get_queue_front();

    AST_Node *className = new AST_Node("ClassName", Node::IDENTIFIER);     // this node is temporary
    AST_Node *inheritance = new AST_Node("Inheritance", Node::IDENTIFIER); // this node is temporary
    if (inheritance_node != nullptr)
        *inheritance_node = inheritance;
    AST_Node *classb = new AST_Node("ClassBody", Node::BLOCK); // this node is permanent

    // Append the temporary nodes to the classdef node
    std::vector<AST_Node *> children = {className, inheritance, classb};
    classdef->add_children(children);

    this->add_n_to_queue({className, inheritance}); // Add the new nodes to the queue

    return classb;
}

inline void PHPSemanticASTactions::ast_IDENTIFIER_identifier(const std::string &id_value)
{
    // Associated with rule IDENTIFIER -> identifier

    std::cout << "next id type: " << static_cast<int>(this->next_id_type) << std::endl;
    // Do NOT pop, since there might be something after variable (like ++ or --)
    Node t = this->next_identifier_variable
                 ? Node::VARIABLE
                 : Node::IDENTIFIER;

    if (this->next_id_type == IDType::DATATYPE)
    {
        t = Node::DATATYPE_CLASS;
    }
    else if (this->next_id_type == IDType::FUNC_CALL)
    {
        t = Node::FUNCTION_CALL;
    }

    bool param = false;
    bool catch_data_type = false;
    std::string v = this->next_datatype_nullable ? "?" + id_value : id_value;
    AST_Node *id_node = new AST_Node(v, t);

    if (this->next_id_expression)
    {
        std::cout << "branch 1" << std::endl;
        this->append_or_override(id_value, t, QDIR::BACK);
    }
    else if (this->next_id_type == IDType::CLASS_VARIABLE)
    {
        std::cout << "branch 2" << std::endl;
        this->add_class_member(id_value, t);
    }
    else if (this->next_id_type == IDType::FUNC_CALL)
    {
        std::cout << "function call: " << id_value << std::endl;
        this->change_value_back(id_value, t);
    }
    else if (this->next_id_type == IDType::PARAMETER || this->next_id_type == IDType::CATCH_PARAM)
    {
        std::cout << "parameter value: " << id_value << std::endl;
        this->append(id_node, QDIR::BACK);
        this->pop(QDIR::BACK);
    }
    else if (this->next_id_type == IDType::GLOBAL)
    {
        std::cout << "branch 4" << std::endl;
        this->append(id_node, QDIR::BACK);
    }
    else if (this->next_id_type == IDType::OBJECT_PROPERTY)
    {
        std::cout << "branch 5" << std::endl;
        this->object_property(id_value);
    }
    else if (this->next_id_type == IDType::DATATYPE)
    {
        const AST_Node *back = this->get_queue_back(false);

        if (back && (back->get_type() == Node::DATATYPE ||
                     back->get_value() == "Parameter" ||
                     back->get_value() == "CatchDataType"))
        {
            param = back->get_value() == "Parameter";
            catch_data_type = back->get_value() == "CatchDataType";
            this->change_value_back(v, t, !param && !catch_data_type);
        }
        else
        {
            this->append(id_node, QDIR::BACK);
        }
    }
    else if (this->next_id_type == IDType::FOEACH_ARRAY || this->next_id_type == IDType::FOREACH_VARIABLE ||
             this->next_id_type == IDType::FOREACH_KEY)
    {
        this->change_value_back(v, t);
    }
    else
    {
        std::cout << "branch 6" << std::endl;
        // A function definition or class name, datatype class name
        bool should_pop =
            this->next_id_type == IDType::FUNC_NAME ||
            this->next_id_type == IDType::CLASS_NAME ||
            this->next_id_type == IDType::INHERITANCE ||
            this->next_id_type == IDType::METHOD_NAME;

        this->change_value_front(v, t,
                                 should_pop);
    }
    this->next_identifier_variable = false;

    this->fill_symtable(v, this->next_id_type, get_access_specifier());
    // If we are currently on DATATYPE class name, next id will be class variable
    if (this->next_id_type == IDType::DATATYPE)
    {
        // if (!param)
        // {
        //     this->next_id_type = IDType::CLASS_VARIABLE;
        // }
        // else
        //     this->next_id_type = IDType::PARAMETER;
        if (param)
        {
            this->next_id_type = IDType::PARAMETER;
        }
        else if (catch_data_type)
        {
            this->next_id_type = IDType::CATCH_PARAM;
        }
        else
        {
            this->next_id_type = IDType::CLASS_VARIABLE;
        }

        this->next_datatype_nullable = false;
    }
    else
    {
        this->next_id_type = IDType::NONE;
    }

    // this->change_value_front(id_value);
}

inline void PHPSemanticASTactions::pop_identifier()
{
    // Pops the identifier from the queue
    if (this->next_id_expression)
    {
        this->get_queue_back();
    }
    else
    {
        this->get_queue_front();
    }
}

inline void PHPSemanticASTactions::ast_INHERITANCE_extends_CLASSNAME()
{
    this->change_value_front("ClassName", Node::IDENTIFIER, false);
}

inline void PHPSemanticASTactions::ast_EXPRESSION_eq_EXPRESSION()
{
    // Associated with rule EXPRESSION = EXPRESSION

    this->expression_operator_expression("=");
}

inline void PHPSemanticASTactions::ast_EXPRESSION_plus_EXPRESSION()
{
    // Associated with rule EXPRESSION -> EXPRESSION + EXPRESSION

    this->expression_operator_expression("+");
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

inline void PHPSemanticASTactions::ast_COMMAND_WHILESTATEMENT()
{
    // Associated with rule COMMAND -> WHILESTATEMENT
    // Creates new AST node WhileStatement
    // Returns the new AST node

    AST_Node *condition = new AST_Node("Condition", Node::EXPRESSION);
    AST_Node *block = new AST_Node("Block", Node::BLOCK);

    AST_Node *while_statement = this->make_tree("WhileStatement", Node::STATEMENT, condition, block);

    this->add_tree_node(while_statement, QDIR::BACK);

    this->add_n_to_queue({block, condition});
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

inline void PHPSemanticASTactions::ast_COMMAND_FOREACHLOOP()
{
    // Associated with rule COMMAND -> FOREACHLOOP
    // Creates new AST node ForeachLoop
    // Returns the new AST node

    AST_Node *array = new AST_Node("Array", Node::EXPRESSION);
    AST_Node *key = new AST_Node("Key", Node::VARIABLE);
    AST_Node *value = new AST_Node("Value", Node::VARIABLE);
    AST_Node *block = new AST_Node("Block", Node::BLOCK);

    AST_Node *foreach_loop = this->make_tree("ForeachStatement", Node::STATEMENT, array, key, value, block);

    this->add_tree_node(foreach_loop, QDIR::BACK);

    this->add_n_to_queue({block, value, key, array});
    this->next_id_type = IDType::FOEACH_ARRAY;
}

inline AST_Node *PHPSemanticASTactions::ast_COMMAND_IFSTATEMENT()
{

    AST_Node *condition = new AST_Node("Condition", Node::EXPRESSION);
    AST_Node *block = new AST_Node("Block", Node::BLOCK);

    AST_Node *if_stmt = this->make_tree("IfStatement", Node::STATEMENT, condition, block);

    this->add_tree_node(if_stmt, QDIR::BACK);

    this->add_n_to_queue({block, condition});

    return if_stmt;
}

inline void PHPSemanticASTactions::ast_ELSEIFSTATEMENT(AST_Node *if_node)
{
    if (if_node == nullptr)
    {
        throw std::runtime_error("If node is null");
    }

    AST_Node *condition = new AST_Node("Condition", Node::EXPRESSION);
    AST_Node *block = new AST_Node("Block", Node::BLOCK);

    AST_Node *elseif_stmt = this->make_tree("ElseIfStatement", Node::STATEMENT, condition, block);

    if_node->add_child(elseif_stmt);

    this->add_n_to_queue({block, condition});
}

inline void PHPSemanticASTactions::ast_ELSESTATEMENT(AST_Node *if_node)
{
    if (if_node == nullptr)
    {
        throw std::runtime_error("If node is null");
    }

    AST_Node *else_stmt = this->make_tree("Else", Node::BLOCK);

    if_node->add_child(else_stmt);

    this->add_to_queue(else_stmt);
}

inline AST_Node *PHPSemanticASTactions::ast_TRYSTATEMENT()
{
    // Associated with rule COMMAND -> TRYCATCHSTATEMENT
    // Creates new AST node TryCatchStatement
    // Returns the new AST node

    AST_Node *try_block = new AST_Node("Block", Node::BLOCK);

    AST_Node *try_catch_stmt = this->make_tree("TryCatchFinallyStatement", Node::STATEMENT, try_block);

    this->add_tree_node(try_catch_stmt, QDIR::BACK);

    this->add_to_queue(try_block);

    return try_catch_stmt;
}

inline void PHPSemanticASTactions::ast_CATCHSTATEMENT(AST_Node *try_node)
{
    // Associated with rule CATCHSTATEMENT -> catch ( DATATYPE VARIABLE ) BRACEDBODY
    // Creates new AST node CatchStatement
    // Returns the new AST node

    AST_Node *catch_block = new AST_Node("Block", Node::BLOCK);

    AST_Node *catch_datatype = new AST_Node("CatchDataType", Node::DATATYPE);

    AST_Node *catch_stmt = this->make_tree("Catch", Node::STATEMENT, catch_datatype, catch_block);

    try_node->add_child(catch_stmt);

    this->add_n_to_queue({catch_block, catch_datatype});
}

inline void PHPSemanticASTactions::ast_FINALLYSTATEMENT(AST_Node *try_node)
{
    // Associated with rule FINALLYSTATEMENT -> finally BRACEDBODY

    AST_Node *finally_block = new AST_Node("Block", Node::BLOCK);

    AST_Node *finally_stmt = this->make_tree("Finally", Node::STATEMENT, finally_block);

    try_node->add_child(finally_stmt);

    this->add_to_queue(finally_block);
}

inline AST_Node *PHPSemanticASTactions::ast_FUNCTIONDEF()
{
    // Associated with rule STATEMENT -> FUNCTIONDEF
    // Creates new AST node FunctionDef
    // Returns params node

    AST_Node *functionName = new AST_Node("FunctionName", Node::IDENTIFIER);
    AST_Node *params = new AST_Node("Parameters", Node::FUNCTION_PARAMS);
    AST_Node *return_type = new AST_Node("ReturnType", Node::DATATYPE);
    AST_Node *functionBody = new AST_Node("FunctionBody", Node::BLOCK);
    AST_Node *functiondef = this->make_tree("FunctionDef", Node::FUNCTION, functionName, params, return_type, functionBody);

    // Append it to the root or class
    if (this->get_queue().empty() || this->get_queue_back(false)->get_type() != Node::ACCESS_MODIFIER)
    {
        this->get_ast().insert_root_child(functiondef);
    }
    else
    {
        // its a method
        functiondef->set_type(Node::METHOD);
        this->add_class_member(functiondef);
    }

    this->add_n_to_queue({functionName, functionBody, return_type});

    return params;
}

inline AST_Node *PHPSemanticASTactions::ast_RETURNSTATEMENT()
{
    // Associated with rule RETURNSTATEMENT -> return RETVALUE
    // Creates new AST node ReturnStatement
    // Returns the new AST node

    AST_Node *retValue = new AST_Node("ReturnValue", Node::EXPRESSION);
    AST_Node *returnStmt = this->make_tree("return", Node::STATEMENT, retValue);

    this->add_tree_node(returnStmt, QDIR::BACK);
    this->add_to_queue(retValue);

    return returnStmt;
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

inline void PHPSemanticASTactions::ast_ACCESSMODIFIER(const std::string &mod, AST_Node *class_body)
{
    // Associated with rule ACCESSMODIFIER -> public | private | protected
    // Creates new AST node AccessModifier
    // Returns the new AST node

    AST_Node *access_mod = new AST_Node(mod, Node::ACCESS_MODIFIER);

    class_body->add_child(access_mod);

    this->add_to_queue(access_mod);

    to_access_specifier(mod); // current_access_specifier now stores the access specifier
}

inline void PHPSemanticASTactions::ast_GLOBAL()
{
    // Associated with rule global VARIABLE GLOBALSTATEMENTREST
    // Creates new AST node Global
    // Returns the new AST node

    AST_Node *global = new AST_Node("global", Node::STATEMENT);

    this->add_tree_node(global);

    this->add_to_queue(global);
}

std::unordered_set<DataType> PHPSemanticASTactions::types_from_string(const std::string &type_str) const
{
    return DataType::from_string(type_str, Language::PHP);
}

inline void PHPSemanticASTactions::ast_DATATYPE(const std::string &type_str)
{
    std::string typeN = type_str;
    if (this->next_datatype_nullable)
    {
        typeN = "?" + typeN;
    }

    // this->append_no_pop(typeN, Node::DATATYPE, QDIR::BACK, true);
    if (type_str == "CLASSNAME")
    {
        this->next_id_type = IDType::DATATYPE;
    }
    else
    {
        std::cout << "this->next_id_type: " << static_cast<int>(this->next_id_type) << std::endl;
        const AST_Node *back = this->get_queue_back(false);
        bool is_param = back->get_value() == "Parameter";
        if (back != nullptr && (back->get_type() == Node::DATATYPE || is_param))
        {
            this->change_value_back(typeN, Node::DATATYPE, !is_param);
        }
        else
        {

            this->add_class_member(typeN, Node::DATATYPE, false);
        }

        this->fill_symtable(typeN, IDType::DATATYPE);
        this->next_datatype_nullable = false;
    }
}

inline void PHPSemanticASTactions::ast_FUNCTIONCALL()
{
    // Associated with rule FUNCTIONCALL -> IDENTIFIER ( ARGUMENTS )
    // Creates new AST node FunctionCall
    // Returns the new AST node

    // AST_Node *functionName = new AST_Node("FunctionName", Node::IDENTIFIER);
    this->next_id_type = IDType::FUNC_CALL;
    this->next_id_expression = false;

    AST_Node *args = new AST_Node("Arguments", Node::BLOCK);

    this->append_or_override("FunctionCall", Node::FUNCTION_CALL, QDIR::BACK);
    // We pop it so we can swap the order of the nodes
    AST_Node *functionCall = this->get_queue_back();
    functionCall->add_child(args);

    this->add_n_to_queue({args, functionCall});
}

inline void PHPSemanticASTactions::perform_semantic_action(const Rule &determinant)
{

    const Rule &rule = determinant;
    const std::string rule_key = rule.key();
    std::cout << std::endl;
    this->print_queue();
    std::cout << "rule key: " << rule_key << std::endl;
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
        if (this->next_id_type != IDType::INHERITANCE && this->next_id_type != IDType::DATATYPE)
            this->next_id_type = IDType::CLASS_NAME;
    }
    else if (rule_key == "CLASSPROPERTY->DATATYPE VARIABLE ;")
    {
        // this->next_id_class_member = true;
        this->next_id_type = IDType::CLASS_VARIABLE;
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
        this->next_id_type = IDType::INHERITANCE;
    }
    else if (rule_key == "INHERITANCE->eps")
    {
        this->pop();
        delete helper_ptr; // since no inheritance, delete the node
        helper_ptr = nullptr;
    }
    else if (rule.get_lhs() == "ACCESSMODIFIER")
    {
        const std::string &mod = rule.get_rhs()[0];
        this->ast_ACCESSMODIFIER(mod, block_ptr);
    }
    else if (rule_key == "DATATYPE->? TYPENAME")
    {
        this->next_datatype_nullable = true;
    }
    else if (rule.get_lhs() == "TYPENAME" || rule_key == "DATATYPE->null" || rule_key == "RETURNDATATYPE->void")
    {
        const std::string &type = rule.get_rhs()[0];
        this->ast_DATATYPE(type);
    }
    else if (rule_key == "RETURNTYPESPEC->eps")
    {
        delete this->get_queue_back();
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
        this->next_id_expression = true;

        // this->expression_operator_expression("++", false);
        // this->pop_identifier();
    }
    else if (rule_key == "EXPRESSION->OPERAND" || rule_key == "EXPRESSIONREST->eps")
    {
        this->next_id_expression = false;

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
        this->next_identifier_variable = true;
    }
    else if (rule_key == "FUNCDEFNAME->IDENTIFIER")
    {
        // this->next_id_func_def_name = true;
        // Change only if it is not already set to method name
        if (this->next_id_type != IDType::METHOD_NAME)
            this->next_id_type = IDType::FUNC_NAME;
    }
    else if (rule_key == "OPERAND->VARIABLE VARIABLELVALUETRANSFORM POSTINCDEC")
    {
        this->next_id_expression = true;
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
        this->next_id_expression = true;
    }
    // else if (rule_key == "OBJECTACCESSREST->eps")
    // {
    //     // if (this->preincrement_decrement)
    //     // {
    //     //     this->pop(QDIR::BACK);
    //     //     this->preincrement_decrement = false;
    //     // }
    // }
    else if (rule_key == "VARIABLELVALUETRANSFORM->OBJECTPROPERTYSELECT" || rule_key == "OBJECTACCESSREST->-> IDENTIFIER OBJECTACCESSREST")
    {
        this->next_id_expression = false;
        this->next_id_type = IDType::OBJECT_PROPERTY;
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
        this->body_count++;
    }
    else if (rule_key == "BODY->eps")
    {
        // QDIR dir = this->next_body_end_functiondef ? QDIR::FRONT : QDIR::BACK;
        this->body_count--;
        this->pop(QDIR::BACK); // Pop the body node

        if (this->body_count == 0 && this->last_body_end_functiondef)
        {
            this->last_body_end_functiondef = false;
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
            this->next_id_type = IDType::METHOD_NAME;
        }
    }
    else if (rule_key == "FUNCTIONBODY->BRACEDBODY")
    {
        this->last_body_end_functiondef = true;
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
        helper_ptr = nullptr;
    }
    else if (rule_key == "PARAMETERS->DATATYPE VARIABLE PARAMETERSREST" ||
             rule_key == "PARAMETERSREST->, DATATYPE VARIABLE PARAMETERSREST")
    {
        // this->next_id_parameter = true;
        this->next_id_type = IDType::PARAMETER;
        this->ast_PARAMETER(helper_ptr);
    }
    else if (rule_key == "GLOBALSTATEMENT->global VARIABLE GLOBALSTATEMENTREST")
    {

        ast_GLOBAL();
        this->next_id_type = IDType::GLOBAL;
    }
    else if (rule_key == "GLOBALSTATEMENTREST->, VARIABLE GLOBALSTATEMENTREST")
    {
        this->next_id_type = IDType::GLOBAL;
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

        delete arguments;
        // this->pop(QDIR::BACK);
    }

    else if (rule_key == "EXPRESSIONARGS->EXPRESSION")
    {
        AST_Node *expression = this->make_tree("Expression", Node::EXPRESSION);

        AST_Node *arguments = this->get_queue_back(false);

        this->add_tree_node(expression, QDIR::BACK, false);
        this->add_to_queue(expression);

        arguments->print();
    }
    else if (rule_key == "COMMAND->TRYCATCHSTATEMENT")
    {
        try_nodes.push(this->ast_TRYSTATEMENT());
    }
    else if (rule_key == "CATCHSTATEMENTLIST->CATCHSTATEMENT CATCHSTATEMENTLISTOPT" ||
             rule_key == "CATCHSTATEMENTLISTOPT->CATCHSTATEMENT CATCHSTATEMENTLISTOPT")
    {
        this->ast_CATCHSTATEMENT(try_nodes.top());
        this->next_id_type = IDType::DATATYPE;
    }
    else if (rule_key == "VAROREPS->eps")
    {
        this->pop(QDIR::BACK);
        this->next_id_type = IDType::NONE;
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
        AST_Node *expression = this->make_tree("Expression", Node::EXPRESSION);

        AST_Node *throw_stmt = this->make_tree("Throw", Node::STATEMENT, expression);

        this->add_tree_node(throw_stmt, QDIR::BACK);

        this->add_to_queue(expression);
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
        AST_Node *value = this->make_tree("Value", Node::EXPRESSION);
        AST_Node *key = this->make_tree("Key", Node::KEY, value);

        // this->get_queue_back(false)->add_child(key);
        this->append(key, QDIR::BACK, false);

        this->add_n_to_queue({value, key});
    }
    else if (rule_key == "KEYVALUEPAIRSREST->eps")
    {
        this->pop(QDIR::BACK);
    }
    else if (rule_key == "ARRAYELEMENTS->EXPRESSIONARRAY ARRAYELEMENTSREST" ||
             rule_key == "ARRAYELEMENTSREST->, EXPRESSIONARRAY ARRAYELEMENTSREST")
    {
        AST_Node *expression = this->make_tree("Expression", Node::EXPRESSION);

        // this->get_queue_back(false)->add_child(expression);
        this->append(expression, QDIR::BACK, false, true);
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
             rule_key == "ARRAYACCESSLISTREST->SUBSCRIPT ARRAYACCESSLISTREST")
    {
        if (rule_key == "VARIABLELVALUETRANSFORM->ARRAYACCESSLIST")
        {
            this->get_queue_back(false)->set_type(Node::ARRAY_ACCESS);
        }

        AST_Node *index = this->make_tree("Index", Node::EXPRESSION);

        this->append(index, QDIR::BACK, false, true);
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
        this->next_id_type = IDType::FOREACH_KEY;
    }
    else if (rule_key == "VARSPEC->eps")
    {
        this->fill_symtable("", IDType::FOREACH_KEY_TO_VAL); // Changes the datatype of the newly added key to value in the symbol table
        delete this->get_queue_back();
    }
    else if (rule_key == "VARSPEC->=> VARIABLE")
    {
        this->next_id_type = IDType::FOREACH_VARIABLE;
    }
    else if (rule_key == "BREAKSTATEMENT->break")
    {
        AST_Node *break_stmt = new AST_Node("break", Node::STATEMENT);
        this->add_tree_node(break_stmt, QDIR::BACK);
    }
    else if (rule_key == "CONTINUESTATEMENT->continue")
    {
        AST_Node *continue_stmt = new AST_Node("continue", Node::STATEMENT);
        this->add_tree_node(continue_stmt, QDIR::BACK);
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

    this->print_queue();
    std::cout << std::endl;
}
