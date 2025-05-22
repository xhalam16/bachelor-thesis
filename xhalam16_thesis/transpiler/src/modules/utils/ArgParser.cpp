/**
 * @file ArgParser.cpp
 * @brief Implementation file for the ArgParser class and similar subclasses
 *
 * @author Marek Halamka (xhalam16)
 * @date May 2025
 */

#include "utils/ArgParser.hpp"

#include <iostream>

// ***************** ArgParserArgument *****************
ArgParserArgument::ArgParserArgument(const std::string &name,
                                     const std::string &description,
                                     const std::function<bool(const std::string &)> &validator,
                                     const std::optional<std::string> &default_value)
    : description(description), validator(validator), default_value(default_value), name(name)
{
}

std::string ArgParserArgument::get_value() const
{
    return value.value_or(default_value.value_or(""));
}

bool ArgParserArgument::is_required() const
{
    return !default_value.has_value();
}

bool ArgParserArgument::eq(const std::string &name) const
{
    return this->name == name;
}

bool ArgParserArgument::can_default() const
{
    return !this->is_required() && !this->default_value.value().empty();
}

ArgParserArgument::ArgType ArgParserArgument::get_type() const
{
    return type;
}

std::string ArgParserArgument::id() const
{
    return name;
}

std::string ArgParserArgument::to_string() const
{
    return name;
}
// ***************** CLISwitch *****************

CLIOption::CLIOption(const std::string &name,
                     const std::string &description,
                     const std::string &long_name,
                     const std::optional<std::string> &default_value,
                     bool is_switch,
                     const std::function<bool(const std::string &)> &validator)
    : ArgParserArgument(name, description, validator), long_name(long_name), is_switch(is_switch)
{
    this->type = ArgType::OPTION;
    this->default_value = is_switch ? std::nullopt : default_value;
}

bool CLIOption::get_value_as_bool() const
{
    if (!is_switch)
    {
        throw std::invalid_argument("Not a switch");
    }
    return this->value.has_value();
}

bool CLIOption::is_required() const
{
    if (is_switch)
    {
        return false;
    }

    return ArgParserArgument::is_required();
}

bool CLIOption::can_default() const
{
    if (is_switch)
        return false;

    return ArgParserArgument::can_default();
}

bool CLIOption::has_long_name() const
{
    return !long_name.empty();
}

bool CLIOption::eq(const std::string &name) const
{
    return ArgParserArgument::eq(name) || long_name == name;
}

ArgParserArgument *CLIOption::clone() const
{
    return new CLIOption(*this);
}

std::string CLIOption::id() const
{
    return name.empty() ? long_name : name;
}

std::string CLIOption::to_string() const
{
    std::string res;
    if (!this->name.empty())
    {
        res += "-" + this->name;
    }
    if (this->has_long_name())
    {
        if (!this->name.empty())
        {
            res += ", ";
        }

        res += "--" + this->long_name;
    }

    return res;
}

// ***************** CLIPositional *****************
CLIPositional::CLIPositional(const std::string &name,
                             const std::string &description,
                             const std::optional<std::string> &default_value,
                             const std::function<bool(const std::string &)> &validator)
    : ArgParserArgument(name, description, validator, default_value), position(position_gen())
{
    type = ArgType::POSITIONAL;
}

int CLIPositional::position_gen()
{
    static int position = 0;
    return ++position;
}

ArgParserArgument *CLIPositional::clone() const
{
    return new CLIPositional(*this);
}

// ************ ArgParser *****************

size_t ArgParser::count_positional() const
{
    size_t count = 0;
    for (const auto &arg : arguments)
    {
        if (arg->get_type() == ArgParserArgument::ArgType::POSITIONAL)
        {
            ++count;
        }
    }
    return count;
}

size_t ArgParser::count_options() const
{
    size_t count = 0;
    for (const auto &arg : arguments)
    {
        if (arg->get_type() == ArgParserArgument::ArgType::OPTION)
        {
            ++count;
        }
    }
    return count;
}

std::string ArgParser::get_n_tabs(const std::string &str) const
{
    size_t num_tabs = 1 + str.length() / 8;
    return std::string(num_tabs, '\t');
}

std::string ArgParser::generate_help_msg() const
{
    std::string help_message = "Usage: " + std::string(argv[0]);

    for (const auto &arg : arguments)
    {
        if (arg->get_type() == ArgParserArgument::ArgType::POSITIONAL)
        {
            bool is_required = arg->is_required();
            help_message += is_required ? " <" + arg->name + ">" : " [" + arg->name + "]";
        }
    }

    if (count_options() > 1)
    {
        help_message += " [options]";
    }

    help_message += "\nWhere:\n";

    // Final summary
    for (const auto &arg : arguments)
    {
        ArgParserArgument::ArgType type = arg->get_type();
        if (type == ArgParserArgument::ArgType::POSITIONAL)
        {
            help_message += "  " + arg->to_string() + "\t" + arg->description;
            if (arg->can_default())
            {
                help_message += " (" + COLOR_BLUE("default: ") + arg->default_value.value() + ")";
            }
        }
        else if (type == ArgParserArgument::ArgType::OPTION)
        {
            const CLIOption *option = static_cast<const CLIOption *>(arg);

            help_message += "  " + COLOR_BOLD(option->to_string());

            if (!option->is_switch)
            {
                help_message += COLOR_BOLD(COLOR_BLUE(" <argument>"));
            }

            std::string tabs = this->get_n_tabs(option->name + option->long_name);
            if (option->name.empty() || option->long_name.empty() || option->is_switch)
            {
                tabs += "\t";
            }
            help_message += tabs + option->description;

            if (option->can_default())
            {
                help_message += " (" + COLOR_BLUE("default: ") + option->default_value.value() + ")";
            }
        }
        help_message += "\n";
    }
    // +1 tab for switch
    std::string tabs = this->get_n_tabs(this->HELP_STRING + this->HELP_LONG_STRING) + "\t";
    help_message += COLOR_BOLD("  -" + this->HELP_STRING + ", --" + this->HELP_LONG_STRING) + tabs + "\tShow this help message and exit\n";
    return help_message;
}

ArgParser::ArgParser(int argc, char **argv)
    : argc(argc), argv(argv)
{
}

ArgParser &ArgParser::add_argument(const ArgParserArgument &arg)
{
    this->arguments.push_back(arg.clone());
    return *this;
}

void ArgParser::help(bool is_err) const
{
    std::string help_msg = "\n" + generate_help_msg();
    if (is_err)
    {
        std::cerr << help_msg << std::endl;
    }
    else
    {
        std::cout << help_msg << std::endl;
    }

    exit(INT(is_err));
}

void ArgParser::parse()
{
    // if (argc < 2)
    // {
    //     ERROR("No arguments provided");
    //     help(true);
    // }

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];

        if (arg == "--" + this->HELP_LONG_STRING || arg == "-" + this->HELP_STRING)
        {
            help();
        }

        bool found = false;
        for (auto &argument : arguments)
        {
            bool is_option = argument->get_type() == ArgParserArgument::ArgType::OPTION;
            if (is_option)
            {
                const CLIOption *option = static_cast<const CLIOption *>(argument);
                if (arg == "-" + option->name || (option->has_long_name() && arg == "--" + option->long_name))
                {
                    found = true;
                    if (option->is_switch)
                    {
                        argument->value = this->TRUTH_STRING;
                    }
                    else
                    {
                        if (i + 1 >= argc)
                        {
                            std::cerr << "Missing value for option: " << arg << std::endl;
                            help(true);
                        }
                        argument->value = argv[++i];
                    }

                    if (argument->validator && !argument->validator(argument->get_value()))
                    {
                        ERROR("Invalid value for argument: " + arg);
                        help(true);
                    }

                    break;
                }
            }
            else
            {
                const CLIPositional *positional = static_cast<const CLIPositional *>(argument);
                if (i == positional->position - 1)
                {
                    found = true;
                    if (positional->validator && !positional->validator(arg))
                    {
                        std::cerr << "Invalid value for argument: " << arg << std::endl;
                        help(true);
                    }
                    argument->value = arg;
                    break;
                }
            }
        }

        if (!found)
        {
            std::cerr << "Unknown argument: " << arg << std::endl;
            help(true);
        }
    }

    for (const auto &arg : this->arguments)
    {
        if (arg->is_required() && arg->get_value().empty())
        {
            ERROR("Missing value for required argument: " + arg->to_string());
            help(true);
        }
    }
}

void ArgParser::print_args() const
{
    for (const auto &arg : arguments)
    {
        std::cout << arg->id() << ": " << arg->get_value() << std::endl;
    }
}

ArgParser::~ArgParser()
{
    for (auto &arg : arguments)
    {
        delete arg;
    }
}
