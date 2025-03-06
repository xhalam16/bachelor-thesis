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

    AST_Node *expression1 = new AST_Node("Expression", Node::EXPRESSION);
    AST_Node *expression2 = is_binary ? new AST_Node("Expression", Node::EXPRESSION) : nullptr;

    std::vector<AST_Node *> children = {expression1};
    if (is_binary)
    {
        children.push_back(expression2);
    }

    operator_node->add_children(children);

    this->append_tree_node(operator_node, PHPSemanticASTactions::QDIR::BACK);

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

    return rhs.size() == 3 && rhs[0] == "EXPRESSION" && rhs[2] == "EXPRESSION";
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
        this->append_tree_node(new_node, dir);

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
inline void PHPSemanticASTactions::append_no_pop(const std::string &val, Node type, QDIR dir, bool add_to_q)
{
    AST_Node *new_node = new AST_Node(val, type);

    AST_Node *top = this->get_from_queue(dir, false);

    if (top == nullptr)
    {
        // Appending to root
        this->get_ast().insert_root_child(new_node);
    }
    else
    {
        top->add_child(new_node);
    }

    if (add_to_q)
        this->add_to_queue(new_node);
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

    // Do NOT pop, since there might be something after variable (like ++ or --)
    Node t = this->next_identifier_variable
                 ? Node::VARIABLE
                 : Node::IDENTIFIER;

    if (this->next_id_type == IDType::DATATYPE)
    {
        t = Node::DATATYPE_CLASS;
    }

    std::string v = this->next_datatype_nullable ? "?" + id_value : id_value;

    if (this->next_id_expression)
    {
        // std::cout << "branch 1" << std::endl;
        this->append_or_override(id_value, t, QDIR::BACK);
    }
    else if (this->next_id_type == IDType::CLASS_VARIABLE)
    {
        // std::cout << "branch 2" << std::endl;
        this->add_class_member(id_value, t);
    }
    else if (this->next_id_type == IDType::PARAMETER)
    {
        // std::cout << "branch 3" << std::endl;
        this->change_value_back(id_value, t);
    }
    else if (this->next_id_type == IDType::GLOBAL)
    {
        // std::cout << "branch 4" << std::endl;
        this->append_no_pop(id_value, t, QDIR::BACK, false);
    }
    else if (this->next_id_type == IDType::OBJECT_PROPERTY)
    {
        // std::cout << "branch 5" << std::endl;
        this->object_property(id_value);
    }
    else if (this->next_id_type == IDType::DATATYPE)
    {
        this->append_no_pop(v, t, QDIR::BACK, false);
    }
    else
    {
        // std::cout << "branch 6" << std::endl;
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
        this->next_id_type = IDType::CLASS_VARIABLE;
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

    this->append_tree_node(while_statement);

    this->add_n_to_queue({block, condition});
}

inline AST_Node *PHPSemanticASTactions::ast_COMMAND_IFSTATEMENT()
{

    AST_Node *condition = new AST_Node("Condition", Node::EXPRESSION);
    AST_Node *block = new AST_Node("Block", Node::BLOCK);

    AST_Node *if_stmt = this->make_tree("IfStatement", Node::STATEMENT, condition, block);

    this->append_tree_node(if_stmt);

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

inline AST_Node *PHPSemanticASTactions::ast_FUNCTIONDEF()
{
    // Associated with rule STATEMENT -> FUNCTIONDEF
    // Creates new AST node FunctionDef
    // Returns params node

    AST_Node *functionName = new AST_Node("FunctionName", Node::IDENTIFIER);
    AST_Node *params = new AST_Node("Parameters", Node::BLOCK);
    AST_Node *functionBody = new AST_Node("FunctionBody", Node::BLOCK);
    AST_Node *functiondef = this->make_tree("FunctionDef", Node::FUNCTION, functionName, params, functionBody);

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

    this->add_n_to_queue({functionName, functionBody});

    return params;
}

inline AST_Node *PHPSemanticASTactions::ast_RETURNSTATEMENT()
{
    // Associated with rule RETURNSTATEMENT -> return RETVALUE
    // Creates new AST node ReturnStatement
    // Returns the new AST node

    AST_Node *retValue = new AST_Node("ReturnValue", Node::EXPRESSION);
    AST_Node *returnStmt = this->make_tree("return", Node::STATEMENT, retValue);

    this->append_tree_node(returnStmt);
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

    this->append_tree_node(global);

    this->add_to_queue(global);
}

std::unordered_set<DataType> PHPSemanticASTactions::types_from_string(const std::string &type_str) const
{
    if (type_str.empty())
    {
        return {};
    }

    std::unordered_set<DataType> types = {};
    std::string type_string = type_str;
    if (StrUtils::starts_with(type_string, "?"))
    {
        types.insert(DataType(DataType::DataTypeEnum::NIL));
        type_string = type_string.substr(1);
    }

    std::vector<std::pair<std::string, DataType::DataTypeEnum>> mapping =
        {
            {"int", DataType::DataTypeEnum::INT},
            {"float", DataType::DataTypeEnum::FLOAT},
            {"string", DataType::DataTypeEnum::STRING},
            {"bool", DataType::DataTypeEnum::BOOL},
            {"array", DataType::DataTypeEnum::ARRAY},
            {"null", DataType::DataTypeEnum::NIL},
        };

    bool found = false;
    for (const auto &pair : mapping)
    {
        if (type_string == pair.first)
        {
            types.insert(DataType(pair.second));
            found = true;
            break;
        }
    }

    // its most likely a class name, check
    if (!found)
    {
        if (GlobalSymbolTable::get_instance().class_exists(type_string))
        {
            types.insert(DataType(DataType::DataTypeEnum::CLASS_INSTANCE, type_string));
        }
        else
        {
            throw std::runtime_error("Unknown data type: " + type_string);
        }
    }

    return types;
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
        this->add_class_member(typeN, Node::DATATYPE, false);
        this->fill_symtable(typeN, IDType::DATATYPE);
        this->next_datatype_nullable = false;
    }
}

inline void PHPSemanticASTactions::perform_semantic_action(const Rule &determinant)
{

    const Rule &rule = determinant;
    const std::string rule_key = rule.key();
    // std::cout << std::endl;
    // this->print_queue();
    // std::cout << "rule key: " << rule_key << std::endl;
    static AST_Node *helper_ptr = nullptr;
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
    else if (rule.get_lhs() == "TYPENAME" || rule_key == "DATATYPE->null")
    {
        const std::string &type = rule.get_rhs()[0];
        this->ast_DATATYPE(type);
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
    else if (rule_key == "EXPRESSION->! EXPRESSION")
    {
        this->expression_operator_expression("!", false);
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
        const std::string &string_value = rule.get_terminal_substitution("string");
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
        helper_ptr = this->ast_COMMAND_IFSTATEMENT();
    }
    else if (rule_key == "ELSEIFSTATEMENT->else if ( CONDITIONIFWHILE ) BRACEDBODY")
    {
        this->ast_ELSEIFSTATEMENT(helper_ptr);
    }
    else if (rule_key == "ELSEIFSTATEMENT->eps" || rule_key == "ELSESTATEMENT->eps")
    {
        // this->pop();
        helper_ptr = nullptr;
    }
    else if (rule_key == "ELSESTATEMENT->else BRACEDBODY")
    {
        this->ast_ELSESTATEMENT(helper_ptr);
        helper_ptr = nullptr;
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
    else if (rule_key == "PARAMETERS->VARIABLE PARAMETERSREST" || rule_key == "PARAMETERSREST->, VARIABLE PARAMETERSREST")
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

    // this->print_queue();
    // std::cout << std::endl;
}
