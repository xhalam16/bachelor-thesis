#include "languages/strategies/PHPStrategy.hpp"
#include "semantics/PHPSemanticActions.hpp"
#include "semantics/PHPSemanticASTactions.hpp"
#include "code_generator/PythonCodeGenerator.hpp"
#include <fstream>
#include <iostream>
#include "exceptions/Exceptions.hpp"

void PHPStrategy::remove_php_tags(std::string &content)
{
    const std::regex php_tag(this->PHP_TAG_PATTERN, std::regex_constants::icase);
    content = std::regex_replace(content, php_tag, "");
}

bool PHPStrategy::validate_php_tags(std::string &content)
{
    // this function should validate the correctness of PHP tags
    // should confront to PHP language spec
    std::regex php_tag(this->PHP_TAG_PATTERN, std::regex_constants::icase);

    std::sregex_iterator matches(content.begin(), content.end(), php_tag);
    std::sregex_iterator end;

    unsigned open_tags = 0;

    for (; matches != end; ++matches)
    {
        std::string match_str = matches->str();

        if (this->is_opening_php_tag(match_str))
        {
            if ((open_tags++) > 1)
            {
                return false;
            }
        }
        else
        {
            if ((open_tags--) == 0)
            {
                return false;
            }
        }
    }

    // last tag can be an opening tag (since EOF closes it)
    if (open_tags > 1)
    {
        return false;
    }

    return true;
}

void PHPStrategy::merge_php_tags(std::string &content)
{
    // this func should emrge PHP codes if there are multiple php tags
    std::regex tag_content(R"(<\?(?:php\s|)([\s\S]*?)(?:\?>|$))", std::regex_constants::icase);
    std::string new_content = "";
    std::string c = content;

    std::sregex_iterator matches(c.begin(), c.end(), tag_content);
    std::sregex_iterator end;

    for (; matches != end; ++matches)
    {
        std::string match_str = matches->str();
        std::string match_content = matches->str(1);

        new_content += match_content;
    }

    content = new_content;
}

void PHPStrategy::extract_php_code(std::string &content)
{
    // this func should emrge PHP codes if there are multiple php tags

    if (!this->validate_php_tags(content))
    {
        throw PreprocessorError("Invalid PHP tags");
    }

    // here it should also merge all php tag's content into one
    this->merge_php_tags(content);

    this->remove_php_tags(content);
}

std::string PHPStrategy::get_php_content(const std::string &php_file_path)
{
    if (php_file_path == this->file_name)
    {
        throw PreprocessorError("Cannot include the same file");
    }

    std::ifstream file(php_file_path);
    if (!file.is_open())
    {
        throw PreprocessorError("Included file not found: " + php_file_path);
    }

    std::string c = this->file_get_contents(file);

    this->extract_php_code(c);

    return c;
}

void PHPStrategy::expand_includes(std::string &content, const std::regex &include_regex)
{
    using PreprocessingState = PreprocessingStrategy::PreprocessingState;
    std::cout << "Expending content\n"
              << content << std::endl;
    const std::string INCLUDE_WORD = "require";
    const std::regex INCLUDE_WORD_REGEX(INCLUDE_WORD, std::regex_constants::icase);

    size_t length = content.length();
    for (size_t i = 0; i < length; i++)
    {
        char c = content[i];

        if (c == '"')
        {
            this->get_state() == PreprocessingState::IN_STRING ? this->set_loading_code_state() : this->set_state(PreprocessingState::IN_STRING);
        }

        if ((c == '/' && content[i + 1] == '/') || (c == '#'))
        {
            this->set_state(PreprocessingState::IN_SINGLE_LINE_COMMENT);
        }

        if (c == '\n' && this->get_state() == PreprocessingState::IN_SINGLE_LINE_COMMENT)
        {
            this->set_loading_code_state();
        }

        if (c == '/' && content[i + 1] == '*')
        {
            this->set_state(PreprocessingState::IN_MULTI_LINE_COMMENT);
            i += 1;
            continue;
        }

        if (c == '*' && content[i + 1] == '/')
        {
            this->set_loading_code_state();
            i += 1;
            continue;
        }

        if (this->get_state() != PreprocessingState::LOADING_CODE)
        {
            continue;
        }

        if (tolower(c) == INCLUDE_WORD[0] && std::regex_match(content.substr(i, INCLUDE_WORD.length()), INCLUDE_WORD_REGEX))
        {
            size_t include_position = i;
            std::smatch match;
            std::string include_statement = content.substr(i, content.find(";", i) - i + 1); // +1 to include the semicolon

            if (std::regex_search(include_statement, match, include_regex))
            {
                if (match.position() != 0)
                {
                    // this captures things like double include statements (include include "file.php";)
                    throw PreprocessorError("Invalid include statement");
                }

                std::string include_file = match[1].str().empty() ? match[2].str() : match[1].str();

                // get current folder from the file name
                std::string current_folder = this->file_name.substr(0, this->file_name.find_last_of("/\\"));

                include_file = current_folder + "/" + include_file;
                std::cout << "include file is: " << include_file << std::endl;

                std::string include_content = this->get_php_content(include_file);

                content.replace(include_position, include_statement.length(), include_content);

                // update the length of the content
                length = content.length();
            }
            else
            {
                // skip the include statement
                throw PreprocessorError("Invalid include statement");
            }

            continue;
        }
    }
}

//*********************************PREPROCESSING STRATEGY*********************************//

void PHPStrategy::process(std::string &code)
{
    std::regex include_regex(this->PHP_INCLUDE_PATTERN, std::regex_constants::icase);
    // this->replace_comments(this->content);
    // this->replace_ml_comments(this->content);
    if (!this->validate_php_tags(code))
    {
        throw PreprocessorError("Invalid PHP tags");
    }

    // this->expand_includes(this->content, include_regex);
    this->extract_php_code(code);

    this->set_loading_code_state();
    this->expand_includes(code, include_regex);
}

//*********************************LEX ANALYSIS STRATEGY*********************************//

const TokenRegexMappingType<PHPTokenType> PHPStrategy::get_regex_mapping() const
{
    using namespace std;

    const TokenRegexMappingType<PHPTokenType> mapping = {
        // {, REGEX(R"(\$([_A-Za-z]+[0-9a-zA-Z_]*))")},
        {PHPTokenType::T_DOLLAR, REGEX(R"(\$)")},
        {PHPTokenType::T_STRING, REGEX(R"((["'])((?:\\.|[^\\])*?)\1)")},
        {PHPTokenType::T_ECHO, KEYWORD_REGEX("echo")},
        {PHPTokenType::T_IF, KEYWORD_REGEX_I("if")},
        {PHPTokenType::T_ELSEIF, KEYWORD_REGEX_I("else if")},
        {PHPTokenType::T_ELSE, KEYWORD_REGEX_I("else")},
        {PHPTokenType::T_WHILE, KEYWORD_REGEX_I("while")},
        {PHPTokenType::T_FOR, KEYWORD_REGEX_I("for")},
        {PHPTokenType::T_FOREACH, KEYWORD_REGEX_I("foreach")},
        {PHPTokenType::T_SWITCH, KEYWORD_REGEX_I("switch")},
        {PHPTokenType::T_CASE, KEYWORD_REGEX_I("case")},
        {PHPTokenType::T_DEFAULT, KEYWORD_REGEX_I("default")},
        {PHPTokenType::T_BREAK, KEYWORD_REGEX_I("break")},
        {PHPTokenType::T_CONTINUE, KEYWORD_REGEX_I("continue")},
        {PHPTokenType::T_RETURN, KEYWORD_REGEX_I("return")},
        {PHPTokenType::T_FUNCTION, KEYWORD_REGEX_I("function")},
        {PHPTokenType::T_CLASS, KEYWORD_REGEX_I("class")},
        {PHPTokenType::T_EXTENDS, KEYWORD_REGEX_I("extends")},
        {PHPTokenType::T_PUBLIC, KEYWORD_REGEX_I("public")},
        {PHPTokenType::T_PRIVATE, KEYWORD_REGEX_I("private")},
        {PHPTokenType::T_PROTECTED, KEYWORD_REGEX_I("protected")},
        {PHPTokenType::T_TRY, KEYWORD_REGEX_I("try")},
        {PHPTokenType::T_CATCH, KEYWORD_REGEX_I("catch")},
        {PHPTokenType::T_FINALLY, KEYWORD_REGEX_I("finally")},
        {PHPTokenType::T_THROW, KEYWORD_REGEX_I("throw")},
        {PHPTokenType::T_NEW, KEYWORD_REGEX_I("new")},
        {PHPTokenType::T_GLOBAL, KEYWORD_REGEX_I("global")},
        {PHPTokenType::T_STATIC, KEYWORD_REGEX_I("static")},
        {PHPTokenType::T_AS, KEYWORD_REGEX_I("as")},
        {PHPTokenType::T_ARRAY_KW, KEYWORD_REGEX("array")},
        {PHPTokenType::T_NULLABLE, REGEX(R"(\?)")},
        {PHPTokenType::T_DTYPE_VOID, KEYWORD_REGEX("void")},
        {PHPTokenType::T_DTYPE_INT, KEYWORD_REGEX("int")},
        {PHPTokenType::T_DTYPE_FLOAT, KEYWORD_REGEX("float")},
        {PHPTokenType::T_DTYPE_STRING, KEYWORD_REGEX("string")},
        {PHPTokenType::T_DTYPE_BOOL, KEYWORD_REGEX("bool")},
        {PHPTokenType::T_TRUE, KEYWORD_REGEX_I("true")},
        {PHPTokenType::T_FALSE, KEYWORD_REGEX_I("false")},
        {PHPTokenType::T_NULL, KEYWORD_REGEX_I("null")},

        {PHPTokenType::T_IDENTIFIER, REGEX(R"([_A-Za-z]+[0-9a-zA-Z_]*)")},
        {PHPTokenType::T_FLOAT, REGEX(R"(\d+\.\d+)")},
        {PHPTokenType::T_INTEGER, REGEX(R"(\d+)")},
        {PHPTokenType::T_STRING, REGEX(R"(".*?"|'.*?')")},
        {PHPTokenType::T_INCREMENT, REGEX(R"(\+\+)")},

        {PHPTokenType::T_ARROW, REGEX(R"(->)")},

        {PHPTokenType::T_MULTILINE_COMMENT, REGEX(R"(/\*([\s\S]*?)\*/)")},
        {PHPTokenType::T_COMMENT, REGEX(R"((?:#|//)(.*))")},
        {PHPTokenType::T_PERCENT, REGEX(R"(\%)")},
        {PHPTokenType::T_DECREMENT, REGEX(R"(--)")},
        {PHPTokenType::T_COALESC, REGEX(R"(\?\?)")},
        {PHPTokenType::T_DOT, REGEX(R"(\.)")},
        {PHPTokenType::T_TRIPLE_EQUAL, REGEX(R"(===)")},
        {PHPTokenType::T_EQUAL, REGEX(R"(==)")},
        {PHPTokenType::T_NOT_TRIPLE_EQUAL, REGEX(R"(!==)")},
        {PHPTokenType::T_NOT_EQUAL, REGEX(R"(!=)")},
        {PHPTokenType::T_EQ_ARROW, REGEX(R"(=>)")},
        {PHPTokenType::T_GREATER_EQUAL, REGEX(R"(>=)")},
        {PHPTokenType::T_LESS_EQUAL, REGEX(R"(<=)")},
        {PHPTokenType::T_GREATER, REGEX(R"(>)")},
        {PHPTokenType::T_LESS, REGEX(R"(<)")},
        {PHPTokenType::T_AND, REGEX(R"(&&)")},
        {PHPTokenType::T_OR, REGEX(R"(\|\|)")},
        {PHPTokenType::T_BITWISE_AND, REGEX(R"(&)")},
        {PHPTokenType::T_BITWISE_OR, REGEX(R"(\|)")},
        {PHPTokenType::T_NOT, REGEX(R"(!)")},
        {PHPTokenType::T_ASSIGN, REGEX(R"(=)")},
        {PHPTokenType::T_PLUS_ASSIGN, REGEX(R"(\+=)")},
        {PHPTokenType::T_MINUS_ASSIGN, REGEX(R"(-=)")},
        {PHPTokenType::T_STAR_ASSIGN, REGEX(R"(\*=)")},
        {PHPTokenType::T_SLASH_ASSIGN, REGEX(R"(/=)")},
        {PHPTokenType::T_PLUS, REGEX(R"(\+)")},
        {PHPTokenType::T_MINUS, REGEX(R"(-)")},
        {PHPTokenType::T_STAR, REGEX(R"(\*)")},
        {PHPTokenType::T_SLASH, REGEX(R"(/)")},

        {PHPTokenType::T_LPAREN, REGEX(R"(\()")},
        {PHPTokenType::T_RPAREN, REGEX(R"(\))")},
        {PHPTokenType::T_LBRACE, REGEX(R"(\{)")},
        {PHPTokenType::T_RBRACE, REGEX(R"(\})")},
        {PHPTokenType::T_LBRACKET, REGEX(R"(\[)")},
        {PHPTokenType::T_RBRACKET, REGEX(R"(\])")},
        {PHPTokenType::T_COMMA, REGEX(R"(,)")},
        {PHPTokenType::T_COLON, REGEX(R"(:)")},
        {PHPTokenType::T_SEMICOLON, REGEX(R"(;)")},

        {PHPTokenType::T_EOL, REGEX(R"(\n|\r\n)")},
        {PHPTokenType::T_UNKNOWN, REGEX(R"(.+)")}, // if it doesn't match any of the above, it's unknown

    };

    return mapping;
}

bool PHPStrategy::handle_indentation() const
{
    return false;
}

void PHPStrategy::change_token_type(PHPTokenType &type, PHPTokenType peek) const
{
    UNUSED(peek);
    UNUSED(type);
    // No-op
}

//*********************************PARSING STRATEGY*********************************//
const Grammar PHPStrategy::get_parsing_grammar() const
{
    // Parsing grammar is stored in a file
    return Grammar("grammars/Sub(PHP)rules.txt", "Program");
}

const Grammar PHPStrategy::get_expression_grammar() const
{
    // Expression grammar is stored in a file
    return Grammar("grammars/Sub(PHP)Exp_grammar.txt", "Expression", false);
}

const std::string PHPStrategy::get_expression_end_marker() const
{
    return ";";
}

const PrecedenceTable PHPStrategy::get_precedence_table() const
{
    // TODO: implement this
    // > ... reduce
    // < ... shift
    // = ... equal
    // \0 ... empty
    // Read from file ?
    const PrecedenceTableOperation N = PrecedenceTableOperation::NONE;
    const PrecedenceTableOperation S = PrecedenceTableOperation::SHIFT;  // <
    const PrecedenceTableOperation R = PrecedenceTableOperation::REDUCE; // >
    const PrecedenceTableOperation E = PrecedenceTableOperation::EQUAL;  // =

    /* clang-format off */
    const std::vector<std::vector<PrecedenceTableOperation>> table =
        {
            /*       +     -    *    /   ==   ===   !=  !==   <    >   <=   >=   &&   &   !   ||   |   .   ??   id    (    )   =   +=    -=   *=  /=    $    ,  ->   new    END */
            /* + */ { R ,  R ,  S ,  S ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R , R,  S ,  R , R,  R ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/  S,    R },
            /* - */ { R ,  R ,  S ,  S ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R , R,  S ,  R , R,  R ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
            /* * */ { R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R , R,  S ,  R , R,  R ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
            /* / */ { R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R , R,  S ,  R , R,  R ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
            /* == */{ S ,  S ,  S ,  S ,  N,   N,   N,   N,   S ,  S ,  S ,  S ,  R , R,  S ,  R , R,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /* === */ { S ,  S ,  S ,  S ,  N,   N,   N,   N,   S ,  S ,  S ,  S ,  R , R,  S ,  R , R,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
           /* != */ { S ,  S ,  S ,  S ,  N,   N,   N,   N,   S ,  S ,  S ,  S ,  R , R,  S ,  R , R,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /* !== */ { S ,  S ,  S ,  S ,  N,   N,   N,   N,   S ,  S ,  S ,  S ,  R , R,  S ,  R , R,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
           /* < */  { S ,  S ,  S ,  S ,  R ,  R ,  R ,  R ,  N ,  N ,  N ,  N ,  R , R,  S ,  R , R,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
           /* > */  { S ,  S ,  S ,  S ,  R ,  R ,  R ,  R ,  N ,  N ,  N ,  N ,  R , R,  S ,  R , R,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /* <= */  { S ,  S ,  S ,  S ,  R ,  R ,  R ,  R ,  N ,  N ,  N ,  N ,  R , R,  S ,  R , R,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /* >= */  { S ,  S ,  S ,  S ,  R ,  R ,  R ,  R ,  N ,  N ,  N ,  N ,  R , R,  S ,  R , R,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /* && */  { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  R , S,  S ,  R , S,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /*  & */  { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  R , R,  S ,  R , R,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /* ! */   { R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R , R,  N ,  R , R,  R ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /* || */  { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S , S,  S ,  R , S,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /*  | */  { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  R , S,  S ,  R , R,  S ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /* . */   { S ,  S ,  S ,  S ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R , R,  S ,  R , R,  R ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /* ?? */  { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S , S,  S ,  S , S,  S ,  S ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*S,  R,  N,*/   S,    R },
          /* id */  { R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R , R,  N ,  R , R,  R ,  R ,  N ,  R ,  R , R,   R ,  R ,  R ,  R , /*N,  R,  R,*/   N,    R },
          /* ( */   { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S , S,  S ,  S , S,  S ,  S ,  S ,  S ,  E , S,   S ,  S ,  S ,  S , /*S,  S,  N,*/   S,    N },
          /* ) */   { R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R , R,  N ,  R , R,  R ,  R ,  N ,  N ,  R , R,   R ,  R ,  R ,  R , /*N,  N,  R,*/   N,    R },
          /* = */   { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S , S,  S ,  S , S,  S ,  S ,  S ,  S ,  R , S,   S ,  S ,  S ,  S , /*S,  R,  S,*/   S,    R },
          /* += */  { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S , S,  S ,  S , S,  S ,  S ,  S ,  S ,  R , S,   S ,  S ,  S ,  S , /*S,  R,  R,*/   S,    R },
          /* -= */  { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S , S,  S ,  S , S,  S ,  S ,  S ,  S ,  R , S,   S ,  S ,  S ,  S , /*S,  R,  R,*/   S,    R },
          /* *= */  { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S , S,  S ,  S , S,  S ,  S ,  S ,  S ,  R , S,   S ,  S ,  S ,  S , /*S,  R,  R,*/   S,    R },
          /* /= */  { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S , S,  S ,  S , S,  S ,  S ,  S ,  S ,  R , S,   S ,  S ,  S ,  S , /*S,  R,  R,*/   S,    R },
          /* $ */   /*{ R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  S ,  N ,  R , E,   E ,  E ,  E ,  E ,  N,   R,  S,   N,    R }, */
         // /* , */   { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  N ,  S ,  S ,  S ,  S ,  S ,  R , N,   N ,  N ,  N ,  N , /*S,  S,  N,*/   N,    N },
        //  /* -> */  { N ,  N ,  N ,  N ,  N ,  N ,  N ,  N ,  N ,  N ,  N ,  N ,  N ,  N ,  N ,  N ,  N ,  S ,  E ,  N , R,   R ,  R ,  R ,  R , /*N,*/   N,  E,   S,    R },
          /* new */ { R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R ,  R , R,  R ,  R , R,  R ,  R ,  S ,  S ,  R , R,   R ,  R ,  R ,  R , /*N,  N,  R,*/   N,    R },
          /* ++ */
          /* -- */
          /* END */ { S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S ,  S,   S ,  S , S, S ,  S ,  S ,  S ,  N , S,   S ,  S ,  S ,  S , /*S,  S,  S,*/   S,    N }
        };
    /* clang-format on */

    const std::vector<std::string> rows_cols = {
        "+", "-", "*", "/", "==", "===", "!=", "!==", "<", ">", "<=", ">=", "&&", "&", "!", "||", "|", ".", "??",
        Grammar::IDENTIFIER_PLACEHOLDER_TERMINAL, "(", ")", "=", "+=", "-=", "*=", "/=",
        /*"$", ",", "->",*/ "new", Grammar::EXP_END_MARKER_PLACEHOLDER};

    // const std::vector<PHPTokenType> columns = {
    //     PHPTokenType::T_PLUS, PHPTokenType::T_MINUS, PHPTokenType::T_STAR, PHPTokenType::T_SLASH, PHPTokenType::T_EQUAL, PHPTokenType::T_TRIPLE_EQUAL, PHPTokenType::T_NOT_EQUAL, PHPTokenType::T_NOT_TRIPLE_EQUAL, PHPTokenType::T_LESS,
    //     PHPTokenType::T_GREATER, PHPTokenType::T_LESS_EQUAL, PHPTokenType::T_GREATER_EQUAL, PHPTokenType::T_AND, PHPTokenType::T_NOT, PHPTokenType::T_OR, PHPTokenType::T_DOT, PHPTokenType::T_COALESC, PHPTokenType::T_IDENTIFIER, PHPTokenType::T_LPAREN,
    //     PHPTokenType::T_RPAREN, PHPTokenType::T_PLUS_ASSIGN, PHPTokenType::T_MINUS_ASSIGN, PHPTokenType::T_STAR_ASSIGN, PHPTokenType::T_SLASH_ASSIGN, PHPTokenType::T_EOF};

    return PrecedenceTable(rows_cols, table);
}

//*********************************SEMANTIC STRATEGY*********************************//

SemanticActions *PHPStrategy::get_semantic_actions_instance() const
{
    return new PHPSemanticActions();
}

SemanticASTactions *PHPStrategy::get_semantic_ast_actions_instance() const
{

    return new PHPSemanticASTactions(this->get_parsing_grammar().start_nonterminal());
}

//*********************************CODE GENERATION STRATEGY*********************************//
CodeGenerator *PHPStrategy::get_code_generator(const std::string &output_file)
{
    return new PythonCodeGenerator(output_file);
}
