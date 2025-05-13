/**
 * @file ArgParser.hpp
 * @brief Header file for the arg parser structures and ArgParser class
 *
 * @author Marek Halamka (xhalam16)
 * @date April 2025
 */

#pragma once
#include <functional>
#include <string>
#include <optional>
#include "utils/Utility.hpp"

/**
 * @struct ArgParserArgument
 * @brief Base structure for command line argument parsing
 */
struct ArgParserArgument
{
    enum class ArgType
    {
        OPTION,
        POSITIONAL,
    };

    ArgType type;

    std::string description;

    std::function<bool(const std::string &)> validator;

    std::optional<std::string> default_value;

    std::optional<std::string> value;

    std::string name;

    std::string get_value() const;

    virtual bool is_required() const;

    virtual bool can_default() const;

    virtual bool eq(const std::string &name) const;

    virtual std::string id() const;

    virtual std::string to_string() const;

    ArgType get_type() const;

    ArgParserArgument(const std::string &name,
                      const std::string &description,
                      const std::function<bool(const std::string &)> &validator = nullptr,
                      const std::optional<std::string> &default_value = std::nullopt);

    virtual ArgParserArgument *clone() const = 0;

    virtual ~ArgParserArgument() = default;
};

/**
 * @struct CLIOption
 *
 * @extends ArgParserArgument
 * @brief Structure for command line option
 */
struct CLIOption : public ArgParserArgument
{
    std::string long_name;

    bool is_switch;

    bool get_value_as_bool() const;

    bool has_long_name() const;

    virtual bool is_required() const override;

    virtual bool can_default() const override;

    virtual bool eq(const std::string &name) const override;

    virtual std::string id() const override;

    virtual std::string to_string() const override;

    CLIOption(const std::string &name,
              const std::string &description,
              const std::string &long_name = "",
              const std::optional<std::string> &default_value = std::nullopt,
              bool is_switch = false,
              const std::function<bool(const std::string &)> &validator = nullptr);

    virtual ArgParserArgument *clone() const override;

    virtual ~CLIOption() override = default;
};

/**
 * @struct CLIPositional
 *
 * @extends ArgParserArgument
 * @brief Structure for command line positional argument
 */
struct CLIPositional : public ArgParserArgument
{

    // One-based
    int position;

    CLIPositional(const std::string &name,
                  const std::string &description,
                  const std::optional<std::string> &default_value = std::nullopt,
                  const std::function<bool(const std::string &)> &validator = nullptr);

    virtual ArgParserArgument *clone() const override;

    virtual ~CLIPositional() override = default;

private:
    static int position_gen();
};

/**
 * @class ArgParser
 * @brief Class for parsing command line arguments
 *
 * @note This class is used to parse command line arguments and options.
 */
class ArgParser
{

    int argc;

    char **argv;

    std::vector<ArgParserArgument *> arguments;

    std::string generate_help_msg() const;

    size_t count_positional() const;

    size_t count_options() const;

    template <typename T>
    T convert(const std::string &value) const;

    std::string get_n_tabs(const std::string &str) const;

    inline static const std::string HELP_STRING = "h";

    inline static const std::string HELP_LONG_STRING = "help";

public:
    void help(bool is_err = false) const;

    void print_args() const;

    inline static const std::string TRUTH_STRING = "true";

    ArgParser(int argc, char **argv);

    ArgParser &add_argument(const ArgParserArgument &arg);

    void parse();

    template <typename T>
    T get(const std::string &name) const;

    template <typename T>
    T get(const std::string &name, std::function<T(const std::string &)> converter) const;

    ~ArgParser();
};

// Specialization for bool, must be placed in the header
template <>
inline bool ArgParser::convert<bool>(const std::string &value) const
{
    return value == TRUTH_STRING;
}

// Specialization for string, identity function
template <>
inline std::string ArgParser::convert<std::string>(const std::string &value) const
{
    return value;
}

// Include template implementations
#include "../../templates/ArgParser.tpp"
