#include "semantics/core/SemanticASTactions.hpp"
#include "utils/StrUtils.hpp"

SemanticASTactions::SemanticASTactions(const std::string &root_value) : ast(root_value),
                                                                        global_symbol_table(GlobalSymbolTable::get_instance()),
                                                                        current_class_symbol_table(),
                                                                        next_id_type(IDType::NONE),
                                                                        next_identifier_variable(false),
                                                                        next_id_expression(false),
                                                                        next_datatype_nullable(false),
                                                                        last_body_end_functiondef(false),
                                                                        last_this(false)
{
}

std::string SemanticASTactions::make_optional_dtype(const std::string &type_str)
{
    return OPTIONAL_DATA_TYPE + type_str;
}

bool SemanticASTactions::is_optional_dtype(const std::string &type_str)
{
    return StrUtils::starts_with(type_str, OPTIONAL_DATA_TYPE);
}

// protected

void SemanticASTactions::set_currently_used_access_specifier(AccessSpecifier specifier)
{
    set_access_specifier(specifier);
}

AST &SemanticASTactions::get_ast()
{
    return this->ast;
}

void SemanticASTactions::append_comment(const Comment &comment)
{

    // std::cout << "\n\n\n\nINCOMING COMMENT, QUEUE IS" << std::endl;
    // std::cout << comment.content << std::endl;
    // // std::cout << "last node is " << this->last_node->get_value() << std::endl;
    // this->print_queue();
    // std::cout << "\n\n\n\n\n\n";
    if (!this->get_queue().size() || this->get_queue_back(false)->get_type() == Node::BLOCK)
    {
        Node type = comment.is_multi_line ? Node::ML_COMMENT : Node::COMMENT;
        AST_Node *comment_node = new AST_Node(comment.content, type);
        // Append only if the queue is empty or the last node is a block
        this->add_tree_node(comment_node, QDIR::BACK, false);
    }
}

void SemanticASTactions::set_next_id_type(SemanticASTactions::IDType type)
{
    this->next_id_type = type;
}

SemanticASTactions::IDType SemanticASTactions::get_next_id_type() const
{
    return this->next_id_type;
}

void SemanticASTactions::set_next_identifier_variable(bool value)
{
    this->next_identifier_variable = value;
}

bool SemanticASTactions::get_next_identifier_variable() const
{
    return this->next_identifier_variable;
}

void SemanticASTactions::set_next_id_expression(bool value)
{
    this->next_id_expression = value;
}

bool SemanticASTactions::get_next_id_expression() const
{
    return this->next_id_expression;
}

void SemanticASTactions::set_next_datatype_nullable(bool value)
{
    this->next_datatype_nullable = value;
}

bool SemanticASTactions::get_next_datatype_nullable() const
{
    return this->next_datatype_nullable;
}

const std::deque<AST_Node *> &SemanticASTactions::get_queue() const
{
    return this->nodes_queue;
}

void SemanticASTactions::set_current_class_symbol_table(ClassSymbolTable *table)
{
    this->current_class_symbol_table = table;
}

void SemanticASTactions::set_current_function_symbol_table(FunctionSymbolTable *table)
{
    this->current_function_symbol_table = table;
}

void SemanticASTactions::set_last_body_end_functiondef(bool value)
{
    this->last_body_end_functiondef = value;
}

bool SemanticASTactions::get_last_body_end_functiondef() const
{
    return this->last_body_end_functiondef;
}

unsigned SemanticASTactions::get_body_count() const
{
    return this->body_count;
}

void SemanticASTactions::increment_body_count()
{
    this->body_count++;
}

void SemanticASTactions::decrement_body_count()
{
    this->body_count--;
}

AST_Node *SemanticASTactions::get_queue_front(bool pop)
{
    if (this->nodes_queue.empty())
    {
        throw GeneralError("Queue is empty");
    }

    AST_Node *front = this->nodes_queue.front();
    if (pop)
    {
        this->nodes_queue.pop_front();
    }

    return front;
}

AST_Node *SemanticASTactions::get_queue_back(bool pop)
{
    if (this->nodes_queue.empty())
    {
        throw GeneralError("Queue is empty");
    }

    AST_Node *back = this->nodes_queue.back();
    if (pop)
    {
        this->nodes_queue.pop_back();
    }

    return back;
}

void SemanticASTactions::add_n_to_queue(const std::vector<AST_Node *> &nodes)
{
    for (AST_Node *node : nodes)
    {
        this->add_to_queue(node);
    }
}

void SemanticASTactions::add_to_queue(AST_Node *node)
{
    this->nodes_queue.push_back(node);
}

// Private:
void SemanticASTactions::change_value(const std::string &new_value, Node node_type, QDIR dir, bool pop)
{
    AST_Node *node = dir == QDIR::FRONT ? this->get_queue_front(pop) : this->get_queue_back(pop);

    node->set_value(new_value);
    node->set_type(node_type);
}

void SemanticASTactions::change_value_front(const std::string &new_value, Node node_type, bool pop)
{
    // Changes the value of the front node in the queue
    // If pop is true, the node is popped from the queue
    // Otherwise, the value is changed in place
    this->change_value(new_value, node_type, QDIR::FRONT, pop);
}

void SemanticASTactions::change_value_back(const std::string &new_value, Node node_type, bool pop)
{

    // Changes the value of the back node in the queue
    // If pop is true, the node is popped from the queue
    // Otherwise, the value is changed in place
    this->change_value(new_value, node_type, QDIR::BACK, pop);
}

void SemanticASTactions::pop(SemanticASTactions::QDIR dir)
{
    if (this->nodes_queue.empty())
    {
        return;
    }

    // Pops the front or back node from the queue
    if (dir == SemanticASTactions::QDIR::FRONT)
    {
        this->nodes_queue.pop_front();
    }
    else
    {
        this->nodes_queue.pop_back();
    }
}

void SemanticASTactions::add_tree_node(AST_Node *node, SemanticASTactions::QDIR dir, bool pop_when_not_block)
{
    // Appends a new node to the front or back of the queue
    // If front_queue is true, the node is appended to the front
    // Otherwise, the node is appended to the back

    if (this->nodes_queue.size() > 0)
    {
        AST_Node *parent = dir == SemanticASTactions::QDIR::FRONT ? this->get_queue_front(false) : this->get_queue_back(false);
        if (parent->get_type() == Node::CONDITION)
        {
            parent->add_child(node);
            this->pop(dir);
            return;
        }

        if (parent->get_type() != Node::BLOCK)
        {
            // Pop it
            if (pop_when_not_block)
                this->pop(dir);
            parent->set_value(node->get_value());
            parent->set_type(node->get_type());
            parent->override_children(node);
            // parent = std::move(node);

            // std::cout << "is outside block" << std::endl;
            // exit(1);
            node->remove_self_from_parent();
        }
        else
        {
            parent->add_child(node);
        }
    }
    else
    {
        // append to root
        this->ast.insert_root_child(node);
    }
}

void SemanticASTactions::add_class_member(const std::string &val, Node type, bool pop, bool add_to_q)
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

void SemanticASTactions::add_class_member(AST_Node *member, bool pop, bool add_to_q)
{
    AST_Node *access_mod = this->get_queue_back(pop);
    access_mod->add_child(member);

    if (add_to_q)
    {
        this->add_to_queue(member);
    }
}

void SemanticASTactions::print_queue() const
{
    std::cout << "Queue front: ";
    if (this->nodes_queue.empty())
    {
        std::cout << "EMPTY";
    }
    for (const AST_Node *node : this->nodes_queue)
    {
        std::cout << node->get_value() << " ";
    }
    std::cout << std::endl;
}

AST_Node *SemanticASTactions::get_from_queue(QDIR dir, bool pop)
{
    return dir == QDIR::FRONT ? this->get_queue_front(pop) : this->get_queue_back(pop);
}

// Note: If appending, does POP only if it is not a block
void SemanticASTactions::append_or_override(const std::string &val, Node type, QDIR dir, bool add_to_q)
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

void SemanticASTactions::append(AST_Node *node, QDIR dir, bool pop, bool add_to_q)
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

inline SymbolTable *SemanticASTactions::current_non_class_table()
{
    SymbolTable *symbol_table = &this->global_symbol_table;

    if (this->current_function_symbol_table != nullptr)
    {
        symbol_table = this->current_function_symbol_table;
    }

    return symbol_table;
}

inline SymbolTable *SemanticASTactions::current_non_function_table()
{
    SymbolTable *symbol_table = &this->global_symbol_table;

    if (this->current_class_symbol_table != nullptr)
    {
        symbol_table = this->current_class_symbol_table;
    }

    return symbol_table;
}

void SemanticASTactions::fill_symtable(const std::string &id, SemanticASTactions::IDType id_type, AccessSpecifier specifier)
{
    // UNCOMMENT THIS
    // return;
    std::cout << "Filling symbol table with id: " << id << std::endl;
    std::cout << "Filling symbol table with id type: " << static_cast<int>(id_type) << std::endl;

    static std::string current_class_name = "";
    static std::string current_function_name = "";
    static std::string next_data_type_str = "";
    static std::string foeach_array_name = "";

    static std::string next_parameter_name = "";
    static std::string next_class_property_name = "";
    static bool function_return_type_set = false;

    if (id_type == IDType::DATATYPE)
    {
        std::cout << "datatype string is " << id << std::endl;
        std::cout << "\n\n\n\n\n";
        std::cout << "current id type is " << static_cast<int>(id_type) << std::endl;
        std::cout << "current id value is " << id << std::endl;
        std::cout << "current class name: " << current_class_name << std::endl;
        std::cout << "current function name: " << current_function_name << std::endl;
        std::cout << "next data type: " << next_data_type_str << std::endl;
        std::cout << "next parameter name: " << next_parameter_name << std::endl;
        std::cout << "next class property name: " << next_class_property_name << std::endl;
        std::cout << "foeach array name: " << foeach_array_name << std::endl;
        std::cout << "current function table null? " << (this->current_function_symbol_table == nullptr) << std::endl;
        std::cout << "function return type set? " << function_return_type_set << std::endl;
        next_data_type_str = id;

        if (!next_parameter_name.empty())
        {
            this->fill_function_param(next_parameter_name, next_data_type_str, current_function_name);
            next_parameter_name = "";

            // this->current_function_symbol_table->print();
            next_data_type_str = ""; // Reset
            // this->set_next_id_type(IDType::NONE);
            return;
        }
        else if (!current_function_name.empty() &&
                 current_class_name.empty() &&
                 next_class_property_name.empty())
        {
            // return type
            std::cout << "\n\n\n\n\n";
            std::cout << "current id type is " << static_cast<int>(id_type) << std::endl;
            std::cout << "current id value is " << id << std::endl;
            std::cout << "current class name: " << current_class_name << std::endl;
            std::cout << "current function name: " << current_function_name << std::endl;
            std::cout << "next data type: " << next_data_type_str << std::endl;
            std::cout << "next parameter name: " << next_parameter_name << std::endl;
            std::cout << "next class property name: " << next_class_property_name << std::endl;
            std::cout << "foeach array name: " << foeach_array_name << std::endl;
            // next_data_type_str = "";
            std::cout << "\n\n\n\n\n";
        }

        // Update the data type of the current function or method

        if (this->current_function_symbol_table != nullptr &&
            !function_return_type_set)
        {
            // SymbolTable *symbol_table = &this->global_symbol_table;

            // if (this->current_class_symbol_table != nullptr)
            // {
            //     symbol_table = this->current_class_symbol_table;
            // }
            SymbolTable *symbol_table = this->current_non_function_table();

            std::cout << "setting return type of function " << current_function_name << std::endl;
            std::cout << "to " << id << std::endl;

            SymtableElement &function_symbol = symbol_table->get_symbol(current_function_name);

            function_symbol.set_data_types(this->types_from_string(id));
            // function_return_type_set = true;
            // symbol_table->print();
            // next_data_type_str = ""; // Reset
        }
    }

    if (id_type == IDType::FUNC_BODY)
    {
        function_return_type_set = true;
        return;
    }
    if (id_type == IDType::RESET_FOREACH_ARRAY)
    {
        foeach_array_name = "";
        this->last_this = false;
        return;
    }

    if (id_type == IDType::CLASS_NAME)
    {
        // add to global symbol table and create a new class symbol table
        this->current_class_symbol_table = new ClassSymbolTable(id);
        current_class_name = id;
        this->global_symbol_table.add_class(id, this->current_class_symbol_table);
    }
    else if (id_type == IDType::INHERITANCE)
    {
        // Find its class symbol table and set it as the parent of the current class symbol table
        ClassSymbolTable *parent_class_symbol_table = this->global_symbol_table.get_class_symbol_table(id);
        if (parent_class_symbol_table == nullptr)
        {
            throw GeneralError("Class " + id + " has no symbol table");
        }

        this->current_class_symbol_table->set_parent(parent_class_symbol_table);
    }

    if (id_type == IDType::METHOD_NAME || id_type == IDType::FUNC_NAME)
    {
        next_data_type_str = "";          // Reset
        function_return_type_set = false; // Reset
        this->current_function_symbol_table = new FunctionSymbolTable(id, this->current_class_symbol_table);
    }

    if (id_type == IDType::METHOD_NAME || id_type == IDType::CLASS_VARIABLE)
    {

        // Add to class symbol table
        current_function_name = id_type == IDType::METHOD_NAME ? id : current_function_name;

        std::cout << "current function name: " << current_function_name << std::endl;
        if (specifier == AccessSpecifier::UNUSED)
        {
            throw SyntaxError("Access specifier not set for class attribute" + id);
        }

        if (specifier != AccessSpecifier::PUBLIC && this->is_ctor_name(id))
        {
            throw SyntaxError("Constructors are only supported as public");
        }
        // this->current_class_symbol_table->add_class_member(id, specifier, id_type == IDType::METHOD_NAME);

        std::unordered_set<DataType> data_types = this->types_from_string(next_data_type_str);

        std::cout << "adding class variable " << id << std::endl;
        bool inPython = this->lang() == Language::PYTHON;

        if (id_type == IDType::METHOD_NAME)
        {
            this->current_class_symbol_table->add_method(id, specifier, this->current_function_symbol_table);
        }
        else if (!inPython)
        {
            this->current_class_symbol_table->add_class_variable(id, specifier, data_types);
        }

        // id_type == IDType::METHOD_NAME ? this->current_class_symbol_table->add_method(id, specifier, this->current_function_symbol_table)
        //                                : this->current_class_symbol_table->add_class_variable(id, specifier, data_types);

        next_data_type_str = ""; // Reset
                                 // this->current_class_symbol_table->print();
    }

    if (id_type == IDType::FUNC_NAME)
    {
        // Add to global symbol table
        current_function_name = id;
        this->global_symbol_table.add_function(id, this->current_function_symbol_table);
    }

    if (id_type == IDType::PARAMETER)
    {
        std::cout << "\n\n\n\n\n\nPARAMETER: " << id << std::endl;
        if (next_data_type_str != "")
        {
            std::cout << "\n\n\n\n\n\ndatatype string: \n\n\n\n\n"
                      << next_data_type_str << std::endl;
            // bool is_method = this->current_class_symbol_table != nullptr;

            // std::unordered_set<DataType> param_tpes = this->types_from_string(next_data_type_str);

            // if (is_method)
            // {
            //     this->current_class_symbol_table->add_method_parameter(current_function_name, id, param_tpes);
            // }
            // else
            // {
            //     this->global_symbol_table.add_function_parameter(current_function_name, id, param_tpes);
            // }
            this->fill_function_param(id, next_data_type_str, current_function_name);

            // this->current_function_symbol_table->add_parameter(id, param_tpes); // Adds param as a variable straight into the table
            next_data_type_str = "";  // Reset
            next_parameter_name = ""; // Reset
        }
        else
        {
            next_parameter_name = id;
        }
    }

    if (id_type == IDType::CATCH_PARAM)
    {
        // this->current_catch_symbol_table->add_var(id, this->types_from_string(next_data_type_str));
        // SymbolTable *current_table = &global_symbol_table;
        // if (this->current_function_symbol_table != nullptr)
        // {
        //     current_table = this->current_function_symbol_table;
        // }
        SymbolTable *current_table = this->current_non_class_table();

        current_table->add_var(id, this->types_from_string(next_data_type_str), AccessSpecifier::UNUSED, true);
        next_data_type_str = ""; // Reset
    }

    static std::string foreach_value = "";
    static std::string last_key = "";

    if (id_type == IDType::FOEACH_ARRAY || id_type == IDType::OBJECT_PROPERTY)
    {
        std::cout << "setting foreach array name is " << id << std::endl;
        if (id == "self" || id == "this")
        {
            // ignore self and this
            std::cout << "self or this" << std::endl;
            this->last_this = true;
            throw std::runtime_error("do not change next id type");
        }
        else if (id == "enumerate")
        {
            throw std::runtime_error("do not change next id type");
        }

        // if (id_type == IDType::FOEACH_ARRAY || (id_type == IDType::OBJECT_PROPERTY && this->last_this))
        foeach_array_name = id;
    }
    else if (id_type == IDType::FOREACH_VARIABLE)
    {
        foreach_value = id;
    }

    if (id_type == IDType::FOEACH_ARRAY &&
        !last_key.empty())
    {
        // FOr python, arrays come AFTER the key,value spec, unlike in PHP
        // SO we have to delay till we have the array and then fill the accumulated symbols
        std::cout << "last key is " << last_key << std::endl;
        std::cout << "last this is " << this->last_this << std::endl;
        this->fill_symtable(last_key, IDType::FOREACH_KEY);

        if (foreach_value.empty())
        {
            this->fill_symtable(last_key, IDType::FOREACH_KEY_TO_VAL);
        }
        else
        {
            this->fill_symtable(foreach_value, IDType::FOREACH_VARIABLE);
        }

        last_key = "";
        this->last_this = false;
        foeach_array_name = "";

        return;
    }

    if (id_type == IDType::FOREACH_VARIABLE || id_type == IDType::FOREACH_KEY || id_type == IDType::FOREACH_KEY_TO_VAL)
    {
        bool is_key = id_type == IDType::FOREACH_KEY;
        if (is_key)
        {
            std::cout << "setting last key to " << id << std::endl;
            last_key = id;
        }
        // Find the array
        // SymbolTable *current_table = &global_symbol_table;
        // if (this->current_function_symbol_table != nullptr)
        // {
        //     current_table = this->current_function_symbol_table;
        // }
        SymbolTable *current_table = this->current_non_class_table();

        std::cout << "foreach array name is " << foeach_array_name << std::endl;
        std::cout << "last this is " << this->last_this << std::endl;

        // current_table->print();

        if (foeach_array_name.empty())
        {
            // Delay
            return;
        }
        if (this->last_this && this->current_class_symbol_table != nullptr)
        {
            std::cout << "last this is true" << std::endl;
            current_table = this->current_class_symbol_table;
            // last_this = false;
            // this->last_this = false;
        }
        current_table->print();

        const SymtableElement &elem = current_table->get_symbol(foeach_array_name);

        std::cout << "elem is " << elem << std::endl;

        if (elem.get_data_types().size() == 0)
        {
            throw NameError("Array " + foeach_array_name + " not found");
        }

        std::unordered_set<DataType> resulting_types;

        for (const DataType &dt : elem.get_data_types())
        {
            if (dt.type_name != DataType::DataTypeEnum::ARRAY && dt.type_name != DataType::DataTypeEnum::DICTIONARY)
            {
                continue;
            }
            if (!is_key || id_type == IDType::FOREACH_KEY_TO_VAL)
            {
                std::cout << dt << std::endl;
                if (!dt.array_types || dt.array_types->size() == 0)
                {
                    resulting_types.insert(DataType(DataType::DataTypeEnum::ANY));
                }
                else
                {

                    resulting_types.insert(dt.get_array_types().begin(), dt.get_array_types().end());
                }
            }
            else
            {
                DataType key_type =
                    dt.type_name == DataType::DataTypeEnum::ARRAY
                        ? DataType::DataTypeEnum::INT
                        : DataType::DataTypeEnum::STRING;

                resulting_types.insert(key_type);
            }
        }

        if (id_type == IDType::FOREACH_KEY_TO_VAL)
        {

            std::cout << "last key is " << last_key << std::endl;
            std::cout << "changing key" << last_key << " to value" << std::endl;
            std::cout << "current foreach array name is " << foeach_array_name << std::endl;

            this->current_non_class_table()->get_symbol(last_key).set_data_types(resulting_types);
            this->current_non_class_table()->print();
            // current_table->get_symbol(last_key)
            //     .set_data_types(resulting_types);

            last_key = "";
            foeach_array_name = "";
        }
        else
        {

            std::cout << "adding var " << id << " to symbol table" << std::endl;
            this->current_non_class_table()->add_var(id, resulting_types);

            if (!is_key)
            {
                last_key = "";
            }
        }
    }
}

void SemanticASTactions::fill_function_param(const std::string &id, const std::string &type, const std::string &function_name)
{
    // Add the parameter to the current function symbol table
    std::unordered_set<DataType> data_types = this->types_from_string(type);

    if (this->current_class_symbol_table != nullptr)
    {
        this->current_class_symbol_table->add_method_parameter(function_name, id, data_types);
    }
    else
    {
        this->global_symbol_table.add_function_parameter(function_name, id, data_types);
    }
}

// public
const AST &SemanticASTactions::get_ast() const
{
    return this->ast;
}

// AST actions

void SemanticASTactions::ast_object_property(const std::string &prop_name)
{
    // Associated with rule OBJECTPROPERTYSELECT->->IDENTIFIER
    // Changes the value of the front node in the queue to the property name

    AST_Node *property = new AST_Node(prop_name, Node::IDENTIFIER);

    AST_Node *object = this->get_queue_back();

    object->add_child(property);

    this->add_to_queue(property);
}

AST_Node *SemanticASTactions::ast_RETURNSTATEMENT()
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

void SemanticASTactions::ast_DATATYPE(const std::string &type_str)
{
    std::string typeN = type_str;
    if (this->get_next_datatype_nullable())
    {
        typeN = make_optional_dtype(type_str);
    }

    // this->append_no_pop(typeN, Node::DATATYPE, QDIR::BACK, true);
    if (type_str == "CLASSNAME")
    {
        // this->next_id_type = IDType::DATATYPE;
        this->set_next_id_type(IDType::DATATYPE);
    }
    else
    {
        std::cout << "this->next_id_type: " << static_cast<int>(this->get_next_id_type()) << std::endl;
        const AST_Node *back = this->get_queue_back(false);
        if (back != nullptr && (back->get_type() == Node::DATATYPE || back->get_value() == "Parameter"))
        {
            bool is_param = back->get_value() == "Parameter";
            this->change_value_back(typeN, Node::DATATYPE, !is_param);
        }
        else
        {

            this->add_class_member(typeN, Node::DATATYPE, false);
        }

        // UNCOMMENT THIS!
        this->fill_symtable(typeN, IDType::DATATYPE);

        // this->next_datatype_nullable = false;
        this->set_next_datatype_nullable(false);
    }
}

AST_Node *SemanticASTactions::ast_FUNCTIONDEF()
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

void SemanticASTactions::ast_IDENTIFIER_identifier(const std::string &id_value)
{
    // Associated with rule IDENTIFIER -> identifier

    IDType next_id = this->next_id_type;

    std::cout
        << "next id type: " << static_cast<int>(this->next_id_type) << std::endl;
    // Do NOT pop, since there might be something after variable (like ++ or --)
    Node t = this->next_identifier_variable
                 ? Node::VARIABLE
                 : Node::IDENTIFIER;

    if (next_id == IDType::DATATYPE)
    {
        t = Node::DATATYPE_CLASS;
    }
    else if (next_id == IDType::FUNC_CALL)
    {
        t = Node::FUNCTION_CALL;
    }

    bool param = false;
    bool catch_data_type = false;
    std::string v = this->next_datatype_nullable ? this->make_optional_dtype(id_value) : id_value;

    if (this->next_id_expression)
    {
        std::cout << "branch 1" << std::endl;
        this->append_or_override(id_value, t, QDIR::BACK);
    }
    else if (next_id == IDType::CLASS_VARIABLE)
    {
        std::cout << "branch 2" << std::endl;
        this->add_class_member(id_value, t);
    }
    else if (next_id == IDType::FUNC_CALL)
    {
        std::cout << "function call: " << id_value << std::endl;
        this->change_value_back(id_value, t);
    }
    else if (next_id == IDType::CATCH_PARAM)
    {
        AST_Node *id_node = new AST_Node(v, t);
        this->append(id_node, QDIR::BACK);
        this->pop(QDIR::BACK);
    }
    else if (next_id == IDType::PARAMETER)
    {
        std::cout << "parameter value: " << id_value << std::endl;
        AST_Node *id_node = new AST_Node(v, t);
        // this->append(id_node, QDIR::BACK);
        this->ast_handle_param(id_node);
        this->pop(QDIR::BACK);
    }
    else if (next_id == IDType::GLOBAL)
    {
        std::cout << "branch 4" << std::endl;
        AST_Node *id_node = new AST_Node(v, t);
        this->append(id_node, QDIR::BACK);
    }
    else if (next_id == IDType::OBJECT_PROPERTY)
    {
        std::cout << "branch 5" << std::endl;
        this->ast_object_property(id_value);
    }
    else if (next_id == IDType::DATATYPE)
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
            AST_Node *id_node = new AST_Node(v, t);
            this->append(id_node, QDIR::BACK);
        }
    }
    else if (next_id == IDType::FOEACH_ARRAY || next_id == IDType::FOREACH_VARIABLE ||
             next_id == IDType::FOREACH_KEY)
    {
        this->change_value_back(v, t);
    }
    else
    {
        std::cout << "branch 6" << std::endl;
        // A function definition or class name, datatype class name
        bool should_pop =
            next_id == IDType::FUNC_NAME ||
            next_id == IDType::CLASS_NAME ||
            next_id == IDType::INHERITANCE ||
            next_id == IDType::METHOD_NAME;

        this->change_value_front(v, t,
                                 should_pop);
    }

    this->next_identifier_variable = false;

    try
    {
        this->fill_symtable(v, next_id, get_access_specifier());
    }
    catch (const std::runtime_error &)
    {
        std::cout << "msg received, but not handled" << std::endl;
        // this means that we should nto change the next id type
        return;
    }

    // If we are currently on DATATYPE class name, next id will be class variable
    // This is usually useable only for PHP, because types come BEFORE the variable name
    // In Python, the variable name comes first
    if (next_id == IDType::DATATYPE)
    {
        // std::cout << "\n\n\n\nclass datatype\n\n\n\n"
        //           << std::endl;
        // if (!param)
        // {
        //     this->next_id_type = IDType::CLASS_VARIABLE;
        // }
        // else
        //     this->next_id_type = IDType::PARAMETER;
        if (param)
        {
            // this->next_id_type = IDType::PARAMETER;
            this->set_next_id_type(IDType::PARAMETER);
        }
        else if (catch_data_type)
        {
            // this->next_id_type = IDType::CATCH_PARAM;
            this->set_next_id_type(IDType::CATCH_PARAM);
        }
        else
        {
            // this->next_id_type = IDType::CLASS_VARIABLE;
            this->set_next_id_type(IDType::CLASS_VARIABLE);
        }

        this->next_datatype_nullable = false;
    }
    else
    {
        // this->next_id_type = IDType::NONE;
        this->set_next_id_type(IDType::NONE);
    }

    // this->change_value_front(id_value);
}

void SemanticASTactions::ast_LITERAL_literal(const std::string &literal_value, Node literal_type)
{
    // Associated with rule LITERAL -> literal
    // Changes the value of the front node in the queue to the literal

    this->change_value_back(literal_value, literal_type);
}

bool SemanticASTactions::is_expression_op_expression(const Rule &r)
{
    // Checks if the rule is of the form EXPRESSION -> EXPRESSION op EXPRESSION
    // or EXPRESSION -> EXPRESSION op

    const std::vector<std::string> &rhs = r.get_rhs();
    const std::string &lhs = r.get_lhs();

    return rhs.size() == 3 && rhs[0] == "EXPRESSION" && rhs[2] == "EXPRESSION" && lhs == "EXPRESSION";
}

bool SemanticASTactions::is_op_expression(const Rule &r)
{
    // Checks if the rule is of the form EXPRESSION -> EXPRESSION op

    const std::vector<std::string> &rhs = r.get_rhs();
    const std::string &lhs = r.get_lhs();

    return rhs.size() == 2 && rhs[1] == "EXPRESSION" && lhs == "EXPRESSION";
}

void SemanticASTactions::expression_operator_expression(const std::string &op, bool is_binary)
{
    // Associated with rule EXPRESSION -> EXPRESSION op EXPRESSION
    // Changes the value of the front node in the queue to the operator

    Node t = is_binary ? Node::BIN_OP : Node::UN_OP;

    if (this->is_assign_op(op))
    {
        t = Node::ASSIGN;
    }

    // AST_Node *operator_node = new AST_Node(op, t);

    AST_Node *expression1 = new AST_Node("Expression1", Node::EXPRESSION);
    AST_Node *expression2 = is_binary ? new AST_Node("Expression2", Node::EXPRESSION) : nullptr;

    std::vector<AST_Node *> children = {expression1};
    if (is_binary)
    {
        children.push_back(expression2);
    }

    // operator_node->add_children(children);
    AST_Node *operator_node = this->make_tree(op, t, expression1);
    if (expression2)
    {
        operator_node->add_child(expression2);
    }

    this->add_tree_node(operator_node, QDIR::BACK);

    this->add_n_to_queue(children);
}

void SemanticASTactions::ast_STATEMENT_CLASSDEF()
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

AST_Node *SemanticASTactions::ast_CLASSDEF_CLASSNAME_INHERITANCE_CLASSB(AST_Node **inheritance_node)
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

void SemanticASTactions::ast_INHERITANCE_extends_CLASSNAME()
{
    this->change_value_front("ClassName", Node::IDENTIFIER, false);
}

void SemanticASTactions::ast_ACCESSMODIFIER(const std::string &mod, AST_Node *class_body)
{
    // Associated with rule ACCESSMODIFIER -> public | private | protected
    // Creates new AST node AccessModifier
    // Returns the new AST node

    AST_Node *access_mod = new AST_Node(mod, Node::ACCESS_MODIFIER);

    class_body->add_child(access_mod);

    this->add_to_queue(access_mod);

    to_access_specifier(mod); // current_access_specifier now stores the access specifier
}

void SemanticASTactions::ast_COMMAND_WHILESTATEMENT()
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

AST_Node *SemanticASTactions::ast_COMMAND_IFSTATEMENT()
{

    AST_Node *condition = new AST_Node("Condition", Node::EXPRESSION);
    AST_Node *block = new AST_Node("Block", Node::BLOCK);

    AST_Node *if_stmt = this->make_tree("IfStatement", Node::STATEMENT, condition, block);

    this->add_tree_node(if_stmt, QDIR::BACK);

    this->add_n_to_queue({block, condition});

    return if_stmt;
}

void SemanticASTactions::ast_ELSEIFSTATEMENT(AST_Node *if_node)
{
    if (if_node == nullptr)
    {
        throw GeneralError("If node is null");
    }

    AST_Node *condition = new AST_Node("Condition", Node::EXPRESSION);
    AST_Node *block = new AST_Node("Block", Node::BLOCK);

    AST_Node *elseif_stmt = this->make_tree("ElseIfStatement", Node::STATEMENT, condition, block);

    if_node->add_child(elseif_stmt);

    this->add_n_to_queue({block, condition});
}

void SemanticASTactions::ast_ELSESTATEMENT(AST_Node *if_node)
{
    if (if_node == nullptr)
    {
        throw GeneralError("If node is null");
    }

    AST_Node *else_stmt = this->make_tree("Else", Node::BLOCK);

    if_node->add_child(else_stmt);

    this->add_to_queue(else_stmt);
}

void SemanticASTactions::ast_GLOBAL()
{
    // Associated with rule global VARIABLE GLOBALSTATEMENTREST
    // Creates new AST node Global
    // Returns the new AST node

    AST_Node *global = new AST_Node("global", Node::STATEMENT);

    this->add_tree_node(global);

    this->add_to_queue(global);
}

AST_Node *SemanticASTactions::ast_TRYSTATEMENT()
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

void SemanticASTactions::ast_CATCHSTATEMENT(AST_Node *try_node)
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

void SemanticASTactions::ast_FINALLYSTATEMENT(AST_Node *try_node)
{
    // Associated with rule FINALLYSTATEMENT -> finally BRACEDBODY

    AST_Node *finally_block = new AST_Node("Block", Node::BLOCK);

    AST_Node *finally_stmt = this->make_tree("Finally", Node::STATEMENT, finally_block);

    try_node->add_child(finally_stmt);

    this->add_to_queue(finally_block);
}

void SemanticASTactions::ast_THROWSTATEMENT()
{
    // Associated with rule COMMAND -> THROWSTATEMENT
    // Creates new AST node ThrowStatement
    // Returns the new AST node

    AST_Node *expression = this->make_tree("Expression", Node::EXPRESSION);

    AST_Node *throw_stmt = this->make_tree("Throw", Node::STATEMENT, expression);

    this->add_tree_node(throw_stmt, QDIR::BACK);

    this->add_to_queue(expression);
}

void SemanticASTactions::ast_COMMAND_FOREACHLOOP(bool incoming_array)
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
    // this->next_id_type = IDType::FOEACH_ARRAY;
    if (incoming_array)
        this->set_next_id_type(IDType::FOEACH_ARRAY);
}

void SemanticASTactions::ast_BREAK_CONTINUE(const std::string &keyword)
{
    // Associated with rule COMMAND -> BREAK | COMMAND -> CONTINUE
    // Creates new AST node Break or Continue
    // Returns the new AST node

    AST_Node *break_continue = new AST_Node(keyword, Node::STATEMENT);

    this->add_tree_node(break_continue, QDIR::BACK);
}

void SemanticASTactions::ast_FUNCTIONCALL()
{
    // Associated with rule FUNCTIONCALL -> IDENTIFIER ( ARGUMENTS )
    // Creates new AST node FunctionCall
    // Returns the new AST node

    // AST_Node *functionName = new AST_Node("FunctionName", Node::IDENTIFIER);
    // this->next_id_type = IDType::FUNC_CALL;
    this->set_next_id_type(IDType::FUNC_CALL);
    // this->next_id_expression = false;
    this->set_next_id_expression(false);

    AST_Node *args = new AST_Node("Arguments", Node::BLOCK);

    this->append_or_override("FunctionCall", Node::FUNCTION_CALL, QDIR::BACK);
    // We pop it so we can swap the order of the nodes
    AST_Node *functionCall = this->get_queue_back();
    functionCall->add_child(args);

    this->add_n_to_queue({args, functionCall});
}

void SemanticASTactions::ast_FUNCTION_ARGUMENT()
{
    AST_Node *expression = this->make_tree("Expression", Node::EXPRESSION);

    // AST_Node *arguments = this->get_queue_back(false);

    this->add_tree_node(expression, QDIR::BACK, false);
    this->add_to_queue(expression);
}

void SemanticASTactions::ast_ARRAY_ELEMENT()
{
    AST_Node *expression = this->make_tree("Expression", Node::EXPRESSION);

    // this->get_queue_back(false)->add_child(expression);
    this->append(expression, QDIR::BACK, false, true);
}

void SemanticASTactions::ast_DICT_ELEMENT()
{
    AST_Node *value = this->make_tree("Value", Node::EXPRESSION);
    AST_Node *key = this->make_tree("Key", Node::KEY, value);

    // this->get_queue_back(false)->add_child(key);
    this->append(key, QDIR::BACK, false);

    this->add_n_to_queue({value, key});
}

void SemanticASTactions::ast_INDEX()
{
    AST_Node *index = this->make_tree("Index", Node::EXPRESSION);

    this->append(index, QDIR::BACK, false, true);
}

void SemanticASTactions::ast_OBJECT_PROP_CALL()
{
    AST_Node *args = this->make_tree("Arguments", Node::BLOCK);
    this->get_queue_back(false)->set_type(Node::FUNCTION_CALL);

    this->append(args, QDIR::BACK, true, true);
}

SemanticASTactions::~SemanticASTactions()
{
    this->ast.clear();
}
