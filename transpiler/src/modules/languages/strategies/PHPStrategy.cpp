#include "languages/strategies/PHPStrategy.hpp"
#include <fstream>
#include <iostream>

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
        throw std::runtime_error("Invalid PHP tags");
    }

    // here it should also merge all php tag's content into one
    this->merge_php_tags(content);

    this->remove_php_tags(content);
}

std::string PHPStrategy::get_php_content(const std::string &php_file_path)
{
    if (php_file_path == this->file_name)
    {
        throw std::runtime_error("Cannot include the same file");
    }

    std::ifstream file(php_file_path);
    if (!file.is_open())
    {
        throw std::runtime_error("File not found");
    }

    std::string c = this->file_get_contents(file);

    this->extract_php_code(c);

    return c;
}

void PHPStrategy::expand_includes(std::string &content, const std::regex &include_regex)
{
    const std::string INCLUDE_WORD = "include";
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
                    throw std::runtime_error("Invalid include statement");
                }

                std::string include_file = match[1].str().empty() ? match[2].str() : match[1].str();

                std::string include_content = this->get_php_content(include_file);

                content.replace(include_position, include_statement.length(), include_content);

                // update the length of the content
                length = content.length();
            }
            else
            {
                // skip the include statement
                throw std::runtime_error("Invalid include statement");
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
        throw std::runtime_error("Invalid PHP tags");
    }

    // this->expand_includes(this->content, include_regex);
    this->extract_php_code(code);

    this->expand_includes(code, include_regex);
}

//*********************************LEX ANALYSIS STRATEGY*********************************//

const TokenRegexMappingType PHPStrategy::get_regex_mapping() const
{
    using namespace std;

    const TokenRegexMappingType mapping = {
        {T_VARIABLE, REGEX(R"(\$([_A-Za-z]+[0-9a-zA-Z_]*))")},
        {T_STRING, REGEX(R"((["'])((?:\\.|[^\\])*?)\1)")},
        {T_IF, KEYWORD_REGEX_I("if")},
        {T_ELSE, KEYWORD_REGEX_I("else")},
        {T_ELSEIF, KEYWORD_REGEX_I("elseif")},
        {T_WHILE, KEYWORD_REGEX_I("while")},
        {T_FOR, KEYWORD_REGEX_I("for")},
        {T_FOREACH, KEYWORD_REGEX_I("foreach")},
        {T_SWITCH, KEYWORD_REGEX_I("switch")},
        {T_CASE, KEYWORD_REGEX_I("case")},
        {T_DEFAULT, KEYWORD_REGEX_I("default")},
        {T_BREAK, KEYWORD_REGEX_I("break")},
        {T_CONTINUE, KEYWORD_REGEX_I("continue")},
        {T_RETURN, KEYWORD_REGEX_I("return")},
        {T_FUNCTION, KEYWORD_REGEX_I("function")},
        {T_CLASS, KEYWORD_REGEX_I("class")},
        {T_EXTENDS, KEYWORD_REGEX_I("extends")},
        {T_PUBLIC, KEYWORD_REGEX_I("public")},
        {T_PRIVATE, KEYWORD_REGEX_I("private")},
        {T_PROTECTED, KEYWORD_REGEX_I("protected")},
        {T_TRY, KEYWORD_REGEX_I("try")},
        {T_CATCH, KEYWORD_REGEX_I("catch")},
        {T_FINALLY, KEYWORD_REGEX_I("finally")},
        {T_THROW, KEYWORD_REGEX_I("throw")},
        {T_NEW, KEYWORD_REGEX_I("new")},
        {T_GLOBAL, KEYWORD_REGEX_I("global")},
        {T_STATIC, KEYWORD_REGEX_I("static")},
        {T_AS, KEYWORD_REGEX_I("as")},
        {T_TRUE, KEYWORD_REGEX_I("true")},
        {T_FALSE, KEYWORD_REGEX_I("false")},
        {T_NULL, KEYWORD_REGEX_I("null")},
        {T_IDENTIFIER, REGEX(R"([_A-Za-z]+[0-9a-zA-Z_]*)")},
        {T_FLOAT, REGEX(R"(\d+\.\d+)")},
        {T_INTEGER, REGEX(R"(\d+)")},
        {T_STRING, REGEX(R"(".*?")")},
        {T_INCREMENT, REGEX(R"(\+\+)")},

        {T_ARROW, REGEX(R"(->)")},

        {T_PLUS, REGEX(R"(\+)")},
        {T_MINUS, REGEX(R"(-)")},
        {T_STAR, REGEX(R"(\*)")},
        {T_MULTILINE_COMMENT, REGEX(R"(/\*([\s\S]*?)\*/)")},
        {T_COMMENT, REGEX(R"((?:#|//)(.*))")},
        {T_SLASH, REGEX(R"(/)")},
        {T_PERCENT, REGEX(R"(\%)")},
        {T_DECREMENT, REGEX(R"(--)")},
        {T_COALESC, REGEX(R"(\?\?)")},
        {T_DOT, REGEX(R"(\.)")},
        {T_EQUAL, REGEX(R"(==)")},
        {T_NOT_EQUAL, REGEX(R"(!=)")},
        {T_TRIPLE_EQUAL, REGEX(R"(===)")},
        {T_NOT_TRIPLE_EQUAL, REGEX(R"(!==)")},
        {T_GREATER, REGEX(R"(>)")},
        {T_LESS, REGEX(R"(<)")},
        {T_GREATER_EQUAL, REGEX(R"(>=)")},
        {T_LESS_EQUAL, REGEX(R"(<=)")},
        {T_AND, REGEX(R"(&&)")},
        {T_OR, REGEX(R"(\|\|)")},
        {T_NOT, REGEX(R"(!)")},
        {T_EQ_ARROW, REGEX(R"(=>)")},
        {T_ASSIGN, REGEX(R"(=)")},
        {T_PLUS_ASSIGN, REGEX(R"(\+=)")},
        {T_MINUS_ASSIGN, REGEX(R"(-=)")},
        {T_STAR_ASSIGN, REGEX(R"(\*=)")},
        {T_SLASH_ASSIGN, REGEX(R"(/=)")},
        {T_PERCENT_ASSIGN, REGEX(R"(\%=)")},

        {T_SPREAD, REGEX(R"(\.\.\.)")},
        {T_LPAREN, REGEX(R"(\()")},
        {T_RPAREN, REGEX(R"(\))")},
        {T_LBRACE, REGEX(R"(\{)")},
        {T_RBRACE, REGEX(R"(\})")},
        {T_LBRACKET, REGEX(R"(\[)")},
        {T_RBRACKET, REGEX(R"(\])")},
        {T_COMMA, REGEX(R"(,)")},
        {T_COLON, REGEX(R"(:)")},
        {T_SEMICOLON, REGEX(R"(;)")},

        {T_EOL, REGEX(R"(\n|\r\n)")},
        {T_UNKNOWN, REGEX(R"(.+)")}, // if it doesn't match any of the above, it's unknown

    };

    return mapping;
}
