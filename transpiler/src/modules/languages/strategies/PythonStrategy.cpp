/**
 * @file PythonStrategy.cpp
 * @brief Implementation of the PythonStrategy class
 * @see PythonStrategy.hpp for more info
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */

#include "languages/strategies/PythonStrategy.hpp"
#include "semantics/PythonSemanticASTactions.hpp"
#include "semantics/PythonSemanticActions.hpp"
#include "code_generator/PHPCodeGenerator.hpp"
#include <iostream>
#include <sstream>

// Private
bool PythonStrategy::left_is_newline_skip_whitespace(const std::string &content, size_t start_at, size_t *spaces_skipped) const
{
    if (spaces_skipped != nullptr)
        *spaces_skipped = 0;

    int i = start_at;

    // Skip leading whitespace
    while (i >= 0 && (content[i] == ' ' || content[i] == '\t'))
    {
        if (spaces_skipped != nullptr)
            ++(*spaces_skipped);
        i--;
    }

    // Check if the next character is a newline
    if (i >= 0 && content[i] == '\n')
    {
        return true;
    }

    return false; // No newline found
}

bool PythonStrategy::is_only_whitespace_till_newline(const std::string &content, size_t start_at, size_t *end_idx) const
{
    size_t i = start_at;
    for (; i < content.length(); ++i)
    {
        if (content[i] == '\n')
        {
            break;
        }
        else if (content[i] != ' ' && content[i] != '\t')
        {
            return false;
        }
    }
    if (end_idx != nullptr)
    {
        *end_idx = i;
    }
    return true;
}

void PythonStrategy::process(std::string &code)
{
    if (code.empty())
    {
        return;
    }

    std::string result;
    for (size_t i = 0; i < code.length(); ++i)
    {
        if (code[i] == '\n')
        {
            // Condition 1: '\n' at the beginning of the string
            bool is_at_beginning = (i == 0);

            // Condition 2: '\n' whose neighbour to the left is '\n' (with potential whitespace in between)
            bool left_is_newline_with_whitespace = false;
            size_t spaces_to_remove = 0;
            if (i > 0)
            {
                left_is_newline_with_whitespace = left_is_newline_skip_whitespace(code, i - 1, &spaces_to_remove);
            }

            // If it's NOT an empty line or a newline preceded by whitespace and another newline,
            // we handle keeping the newline or removing the sequence.
            if (!(is_at_beginning || left_is_newline_with_whitespace))
            {
                result += '\n';
            }
            else if (left_is_newline_with_whitespace)
            {
                // We don't add the current newline.
                if (result.length() >= spaces_to_remove)
                {
                    result.erase(result.length() - spaces_to_remove, spaces_to_remove);
                }
            }
        }
        else if (code[i] == '\r')
        {
            // Ignore carriage return characters
            continue;
        }
        else if (code[i] == '#')
        {
            // Remove the comment only IF previous character is not a newline
            bool keep_comment = i == 0 || left_is_newline_skip_whitespace(code, i - 1);
            while (i < code.length() && code[i] != '\n')
            {
                if (keep_comment)
                    result += code[i]; // Keep the comment content
                ++i;
            }
            result += '\n'; // Add a newline after the comment
        }
        else if (code[i] == ' ' || code[i] == '\t')
        {
            // Check if it is an empty indent = spaces and then newline
            // If so, remove the spaces (and possibly the newline aswell)
            size_t end = 0;
            if (is_only_whitespace_till_newline(code, i, &end))
            {
                i = end; // Skip the spaces and newline
            }
            else
            {
                result += code[i]; // Keep the space or tab character
            }
        }
        else
        {
            result += code[i]; // Keep non-newline characters
        }
    }

    code = result;
}

const TokenRegexMappingType<PythonTokenType> PythonStrategy::get_regex_mapping() const
{
    using namespace std;

    const TokenRegexMappingType<PythonTokenType> mapping = {
        {PythonTokenType::T_STRING, REGEX(R"((["'])((?:\\.|[^\\])*?)\1)")},
        {PythonTokenType::T_IF, KEYWORD_REGEX("if")},
        {PythonTokenType::T_ELSEIF, KEYWORD_REGEX("elif")},
        {PythonTokenType::T_ELSE, KEYWORD_REGEX("else")},
        {PythonTokenType::T_WHILE, KEYWORD_REGEX("while")},
        {PythonTokenType::T_FOR, KEYWORD_REGEX("for")},
        {PythonTokenType::T_PASS, KEYWORD_REGEX("pass")},
        {PythonTokenType::T_BREAK, KEYWORD_REGEX("break")},
        {PythonTokenType::T_CONTINUE, KEYWORD_REGEX("continue")},
        {PythonTokenType::T_RETURN, KEYWORD_REGEX("return")},
        {PythonTokenType::T_DEF, KEYWORD_REGEX("def")},
        {PythonTokenType::T_CLASS, KEYWORD_REGEX("class")},
        {PythonTokenType::T_TRY, KEYWORD_REGEX("try")},
        {PythonTokenType::T_EXCEPT, KEYWORD_REGEX("except")},
        {PythonTokenType::T_FINALLY, KEYWORD_REGEX("finally")},
        {PythonTokenType::T_RAISE, KEYWORD_REGEX("raise")},
        {PythonTokenType::T_GLOBAL, KEYWORD_REGEX("global")},
        {PythonTokenType::T_TRUE, KEYWORD_REGEX("True")},
        {PythonTokenType::T_FALSE, KEYWORD_REGEX("False")},
        {PythonTokenType::T_NULL, KEYWORD_REGEX("None")},
        {PythonTokenType::T_AS, KEYWORD_REGEX("as")},
        {PythonTokenType::T_IN, KEYWORD_REGEX("in")},

        {PythonTokenType::T_FLOAT, REGEX(R"(\d+\.\d+)")},
        {PythonTokenType::T_INTEGER, REGEX(R"(\d+)")},
        {PythonTokenType::T_STRING, REGEX(R"(".*?"|'.*?')")},

        {PythonTokenType::T_EQUAL, REGEX(R"(==)")},
        {PythonTokenType::T_ASSIGN, REGEX(R"(=)")},
        {PythonTokenType::T_PLUS_ASSIGN, REGEX(R"(\+=)")},
        {PythonTokenType::T_MINUS_ASSIGN, REGEX(R"(-=)")},
        {PythonTokenType::T_STAR_ASSIGN, REGEX(R"(\*=)")},
        {PythonTokenType::T_DOUBLE_SLASH_ASSIGN, REGEX(R"(//=)")},
        {PythonTokenType::T_SLASH_ASSIGN, REGEX(R"(/=)")},

        {PythonTokenType::T_COMMENT, REGEX(R"((?:#)(.*))")},

        {PythonTokenType::T_ARROW, REGEX(R"(->)")},
        {PythonTokenType::T_PLUS, REGEX(R"(\+)")},
        {PythonTokenType::T_MINUS, REGEX(R"(-)")},
        {PythonTokenType::T_STAR, REGEX(R"(\*)")},
        {PythonTokenType::T_DOUBLE_SLASH, REGEX(R"(//)")},
        {PythonTokenType::T_SLASH, REGEX(R"(/)")},
        {PythonTokenType::T_DOT, REGEX(R"(\.)")},
        {PythonTokenType::T_NOT_EQUAL, REGEX(R"(!=)")},
        {PythonTokenType::T_GREATER_EQUAL, REGEX(R"(>=)")},
        {PythonTokenType::T_LESS_EQUAL, REGEX(R"(<=)")},
        {PythonTokenType::T_GREATER, REGEX(R"(>)")},
        {PythonTokenType::T_LESS, REGEX(R"(<)")},

        {PythonTokenType::T_AND, KEYWORD_REGEX(R"(and)")},
        {PythonTokenType::T_BITWISE_AND, REGEX(R"(&)")},
        {PythonTokenType::T_BITWISE_OR, REGEX(R"(\|)")},
        {PythonTokenType::T_OR, KEYWORD_REGEX(R"(or)")},
        {PythonTokenType::T_NOT, KEYWORD_REGEX(R"(not)")},

        {PythonTokenType::T_LPAREN, REGEX(R"(\()")},
        {PythonTokenType::T_RPAREN, REGEX(R"(\))")},
        {PythonTokenType::T_LBRACKET, REGEX(R"(\[)")},
        {PythonTokenType::T_RBRACKET, REGEX(R"(\])")},
        {PythonTokenType::T_LBRACE, REGEX(R"(\{)")},
        {PythonTokenType::T_RBRACE, REGEX(R"(\})")},
        {PythonTokenType::T_COMMA, REGEX(R"(,)")},
        {PythonTokenType::T_WALRUS, REGEX(R"(:=)")},
        {PythonTokenType::T_COLON, REGEX(R"(:)")},

        {PythonTokenType::T_EOL, REGEX(R"(\n|\r\n)")},
        {PythonTokenType::T_DTYPE_INT, KEYWORD_REGEX("int")},
        {PythonTokenType::T_DTYPE_FLOAT, KEYWORD_REGEX("float")},
        {PythonTokenType::T_DTYPE_STRING, KEYWORD_REGEX("str")},
        {PythonTokenType::T_DTYPE_BOOL, KEYWORD_REGEX("bool")},
        {PythonTokenType::T_DTYPE_OPTIONAL, KEYWORD_REGEX("Optional")},
        {PythonTokenType::T_DTYPE_LIST, KEYWORD_REGEX("list")},
        {PythonTokenType::T_DTYPE_DICT, KEYWORD_REGEX("dict")},

        {PythonTokenType::T_IDENTIFIER, REGEX(R"([_A-Za-z]+[0-9a-zA-Z_]*)")},

        {PythonTokenType::T_UNKNOWN, REGEX(R"(.+)")}, // if it doesn't match any of the above, it's unknown

    };

    return mapping;
}

bool PythonStrategy::handle_indentation() const
{
    return true;
}

void PythonStrategy::change_token_type(PythonTokenType &type, PythonTokenType peek) const
{
    if (peek == PythonTokenType::T_LPAREN)
    {
        // Its because the conversion functions have the same name as the types
        // e.g. int(), float(), str(), bool()
        if (type == PythonTokenType::T_DTYPE_INT || type == PythonTokenType::T_DTYPE_FLOAT ||
            type == PythonTokenType::T_DTYPE_STRING || type == PythonTokenType::T_DTYPE_BOOL)
        {
            type = PythonTokenType::T_IDENTIFIER;
        }
    }
}

const Grammar PythonStrategy::get_parsing_grammar() const
{
    return Grammar("grammars/Sub(Python)rules.txt", "Program");
}

const Grammar PythonStrategy::get_expression_grammar() const
{
    return Grammar("grammars/Sub(Python)Exp_grammar.txt", "EXPRESSION", false);
}

const std::string PythonStrategy::get_expression_end_marker() const
{
    return "\n";
}

const PrecedenceTable PythonStrategy::get_precedence_table() const
{

    const PrecedenceTableOperation N = PrecedenceTableOperation::NONE;
    const PrecedenceTableOperation S = PrecedenceTableOperation::SHIFT;  // <
    const PrecedenceTableOperation R = PrecedenceTableOperation::REDUCE; // >
    const PrecedenceTableOperation E = PrecedenceTableOperation::EQUAL;  // =

    /* clang-format off */
    const std::vector<std::vector<PrecedenceTableOperation>> table = 
    {
        /*       +     -    *    /     //   ==    !=    <    >   <=   >=   and  &    not   or   |  id    (    )   =       :=     +=   -=   *=   /=     //=           END */
        /* + */ { R ,  R ,  S ,  S ,   S ,  R ,   R ,   R ,  R ,  R ,  R ,  R , R,    R ,  R ,  R,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* - */ { R ,  R ,  S ,  S ,   S ,  R ,   R ,   R ,  R ,  R ,  R ,  R , R,    R ,  R ,  R,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* * */ { R ,  R ,  R ,  R ,   R ,  R ,   R ,   R ,  R ,  R ,  R ,  R , R,    R ,  R ,  R,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* / */ { R ,  R ,  R ,  R ,   R ,  R ,   R ,   R ,  R ,  R ,  R ,  R , R,    R ,  R ,  R,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* // */{ R ,  R ,  R ,  R ,   R ,  R ,   R ,   R ,  R ,  R ,  R ,  R , R,    R ,  R ,  R,   S ,  S ,  R , /*R,*/   R,    /*R ,  R ,  R ,  R ,     R,*/         R },
        /* == */{ S ,  S ,  S ,  S ,   S ,  R ,   R,    S ,  S ,  S ,  S ,  R , S,    R ,  R ,  S,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* != */ { S ,  S ,  S ,  S ,  S,   R ,   R,    S ,  S ,  S ,  S ,  R , S,    R ,  R ,  S,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* < */  { S ,  S ,  S ,  S ,  S,   R ,   R ,   R ,  R ,  R ,  R ,  R , S,    R ,  R ,  S,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* > */  { S ,  S ,  S ,  S ,  S,   R ,   R ,   R ,  R ,  R ,  R ,  R , S,    R ,  R ,  S,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* <= */  { S ,  S ,  S ,  S , S,   R ,   R ,   R ,  R ,  R ,  R ,  R , S,    R ,  R ,  S,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* >= */  { S ,  S ,  S ,  S , S,   R ,   R ,   R ,  R ,  R ,  R ,  R , S,    R ,  R ,  S,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/        R },
        /* and */ { S ,  S ,  S ,  S , S,   S ,   S ,   S ,  S ,  S ,  S ,  R , S,    S ,  R ,  S,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /*  &  */ { S ,  S ,  S ,  S , S,   R ,   R ,   R ,  R ,  R ,  R ,  R , R,    R ,  R ,  R,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* not */ { S ,  S ,  S ,  S , S,   S ,   S ,   S ,  S ,  S ,  S ,  R , S,    N ,  R ,  S,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* or */  { S ,  S ,  S ,  S , S,   S ,   S ,   S ,  S ,  S ,  S ,  S , S,    S ,  R ,  S,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /*  |  */ { S ,  S ,  S ,  S , S,   R ,   R ,   R ,  R ,  R ,  R ,  R , S,    R ,  R ,  R,   S ,  S ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* id */  { R ,  R ,  R ,  R , R,   R ,   R ,   R ,  R ,  R ,  R ,  R , R,    N ,  R ,  R,   N ,  R ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/         R },
        /* ( */   { S ,  S ,  S ,  S , S,   S ,   S ,   S ,  S ,  S ,  S ,  S , S,    S ,  S ,  S,   S ,  S ,  E , /*S,*/   S,     /*S ,  S ,  S ,  S ,     R,*/         N },
        /* ) */   { R ,  R ,  R ,  R , R,   R ,   R ,   R ,  R ,  R ,  R ,  R , R,    N ,  R ,  R,   N ,  N ,  R , /*R,*/   R,     /*R ,  R ,  R ,  R ,     R,*/        R },
        /* := */  { S ,  S ,  S ,  S , S,   S ,   S ,   S ,  S ,  S ,  S ,  S , S,    S ,  S ,  S,   S ,  S ,  R , /*S,*/   S,     /*S ,  S ,  S ,  S ,     R,*/        R },
        /* END */ { S ,  S ,  S ,  S , S,   S ,   S ,   S ,  S ,  S ,  S ,  S , S,    S ,  S ,  S,   S ,  S ,  N , /*S,*/   S,     /*S ,  S ,  S ,  S ,     R,*/         N }
    };
    /* clang-format on*/

    const std::vector<Symbol> rows_cols = {
        "+", "-", "*", "/", "//", "==", "!=", "<", ">", "<=", ">=", "and","&", "not", "or", "|", 
        Grammar::IDENTIFIER_PLACEHOLDER_TERMINAL
        , "(", ")", ":=", /*"+=", "-=", "*=", "/=", "//=",*/ Grammar::EXP_END_MARKER_PLACEHOLDER
    };


    return PrecedenceTable(rows_cols, table);
}

SemanticActions *PythonStrategy::get_semantic_actions_instance() const
{
    return new PythonSemanticActions();
}

SemanticASTactions *PythonStrategy::get_semantic_ast_actions_instance() const
{
    return new PythonSemanticASTactions(this->get_parsing_grammar().start_nonterminal());
}


CodeGenerator *PythonStrategy::get_code_generator(const std::string &output_file)
{
    return new PHPCodeGenerator(output_file);
}
