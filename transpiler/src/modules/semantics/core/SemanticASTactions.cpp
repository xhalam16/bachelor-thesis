#include "semantics/core/SemanticASTactions.hpp"

SemanticASTactions::SemanticASTactions(const std::string &root_value) : ast(root_value),
                                                                        global_symbol_table(GlobalSymbolTable::get_instance()),
                                                                        current_class_symbol_table()
{
}

// protected
AST &SemanticASTactions::get_ast()
{
    return this->ast;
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

AST_Node *SemanticASTactions::get_queue_front(bool pop)
{
    if (this->nodes_queue.empty())
    {
        throw std::runtime_error("Queue is empty");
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
        throw std::runtime_error("Queue is empty");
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

void SemanticASTactions::fill_symtable(const std::string &id, SemanticASTactions::IDType id_type, AccessSpecifier specifier)
{
    static std::string current_class_name = "";
    static std::string current_function_name = "";
    static std::string next_data_type_str = "";
    static std::string foeach_array_name = "";

    // if (id_type != IDType::NONE)
    // {
    //     std::cout << "Adding symbol " << id << " to symbol table" << std::endl;
    // }

    if (id_type == IDType::DATATYPE)
    {
        next_data_type_str = id;

        // Update the data type of the current function or method

        if (this->current_function_symbol_table != nullptr)
        {
            SymbolTable *symbol_table = &this->global_symbol_table;

            if (this->current_class_symbol_table != nullptr)
            {
                symbol_table = this->current_class_symbol_table;

                // if (current_function_name == "__construct")
                // {
                //     throw std::runtime_error("Constructor cannot have a return type");
                //     return;
                // }
            }

            symbol_table->get_symbol(current_function_name).set_data_types(this->types_from_string(id));
            symbol_table->print();
        }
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
            throw std::runtime_error("Class " + id + " has no symbol table");
        }

        this->current_class_symbol_table->set_parent(parent_class_symbol_table);
    }

    if (id_type == IDType::METHOD_NAME || id_type == IDType::FUNC_NAME)
    {
        this->current_function_symbol_table = new FunctionSymbolTable(id, this->current_class_symbol_table);
    }

    if (id_type == IDType::METHOD_NAME || id_type == IDType::CLASS_VARIABLE)
    {
        // Add to class symbol table
        current_function_name = id_type == IDType::METHOD_NAME ? id : current_function_name;

        if (specifier == AccessSpecifier::UNUSED)
        {
            throw std::runtime_error("Access specifier not set for class variable");
        }
        // this->current_class_symbol_table->add_class_member(id, specifier, id_type == IDType::METHOD_NAME);

        std::unordered_set<DataType> data_types = this->types_from_string(next_data_type_str);

        id_type == IDType::METHOD_NAME ? this->current_class_symbol_table->add_method(id, specifier, this->current_function_symbol_table)
                                       : this->current_class_symbol_table->add_class_variable(id, specifier, data_types);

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
        std::cout << "datatype string: " << next_data_type_str << std::endl;
        bool is_method = this->current_class_symbol_table != nullptr;

        std::unordered_set<DataType> param_tpes = this->types_from_string(next_data_type_str);

        if (is_method)
        {
            this->current_class_symbol_table->add_method_parameter(current_function_name, id, param_tpes);
        }
        else
        {
            this->global_symbol_table.add_function_parameter(current_function_name, id, param_tpes);
        }

        // this->current_function_symbol_table->add_parameter(id, param_tpes); // Adds param as a variable straight into the table
        next_data_type_str = ""; // Reset
    }

    if (id_type == IDType::CATCH_PARAM)
    {
        // this->current_catch_symbol_table->add_var(id, this->types_from_string(next_data_type_str));
        SymbolTable *current_table = &global_symbol_table;
        if (this->current_class_symbol_table != nullptr)
        {
            current_table = this->current_class_symbol_table;
        }

        current_table->add_var(id, this->types_from_string(next_data_type_str), AccessSpecifier::UNUSED, true);
        next_data_type_str = ""; // Reset
    }

    if (id_type == IDType::FOEACH_ARRAY)
    {
        foeach_array_name = id;
    }

    static std::string last_key = "";
    if (id_type == IDType::FOREACH_VARIABLE || id_type == IDType::FOREACH_KEY || id_type == IDType::FOREACH_KEY_TO_VAL)
    {
        bool is_key = id_type == IDType::FOREACH_KEY;
        if (is_key)
        {
            last_key = id;
        }
        // Find the array
        SymbolTable *current_table = &global_symbol_table;
        if (this->current_class_symbol_table != nullptr)
        {
            current_table = this->current_class_symbol_table;
        }

        const SymtableElement &elem = current_table->get_symbol(foeach_array_name);

        if (elem.get_data_types().size() == 0)
        {
            throw std::runtime_error("Array " + foeach_array_name + " not found");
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
                resulting_types.insert(dt.get_array_types().begin(), dt.get_array_types().end());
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

            current_table->get_symbol(last_key).set_data_types(resulting_types);
            last_key = "";
            foeach_array_name = "";
        }
        else
        {

            current_table->add_var(id, resulting_types);
        }
    }
    // else if (id_type == IDType::FOREACH_KEY_TO_VAL)
    // {
    //     // Change the value of the last key to the set of all possible values in the array
    //     SymbolTable *current_table = &global_symbol_table;
    //     if (this->current_class_symbol_table != nullptr)
    //     {
    //         current_table = this->current_class_symbol_table;
    //     }

    //     const SymtableElement &arr = current_table->get_symbol(foeach_array_name);
    //     SymtableElement &key = current_table->get_symbol(last_key);

    //     std::unordered_set<DataType> resulting_types;

    //     for (const DataType &dt : arr.get_data_types())
    //     {
    //         if (dt.type_name != DataType::DataTypeEnum::ARRAY && dt.type_name != DataType::DataTypeEnum::DICTIONARY)
    //         {
    //             continue;
    //         }

    //         resulting_types.insert(dt.get_array_types().begin(), dt.get_array_types().end());
    //     }

    //     key.set_data_types(resulting_types);

    //     // Reset
    //     last_key = "";
    //     foeach_array_name = "";
    // }
}

// public
const AST &SemanticASTactions::get_ast() const
{
    return this->ast;
}
