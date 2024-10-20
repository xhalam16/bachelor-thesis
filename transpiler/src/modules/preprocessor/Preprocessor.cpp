#include "preprocessor/Preprocessor.hpp"
#include <iostream>

Preprocessor::Preprocessor(const std::string &fpath) : file_name(fpath), state(PreprocessingState::INITIAL)
{

    std::ifstream file(fpath);
    if (!file.is_open())
    {
        throw std::runtime_error("File not found");
    }

    this->set_content(file);
}

Preprocessor::Preprocessor(const std::ifstream &file, const std::string &fname) : file_name(fname), state(PreprocessingState::INITIAL)
{
    this->set_content(file);
}

std::string Preprocessor::get_processed_content() const
{
    return this->processed_content;
}

PreprocessingState Preprocessor::get_state() const
{
    return this->state;
}

void Preprocessor::set_content(const std::ifstream &file)
{
    this->content = this->file_get_contents(file);
}

void Preprocessor::set_content(const std::string &content)
{
    this->content = content;
}

void Preprocessor::set_state(PreprocessingState state)
{
    this->state = state;
}

void Preprocessor::reset_state()
{
    this->state = PreprocessingState::INITIAL;
}

void Preprocessor::set_loading_code_state()
{
    this->state = PreprocessingState::LOADING_CODE;
}

std::string Preprocessor::file_get_contents(const std::ifstream &file)
{
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

void Preprocessor::remove_php_tags(std::string &content)
{
    const std::regex php_tag(this->PHP_TAG_PATTERN, std::regex_constants::icase);
    content = std::regex_replace(content, php_tag, "");
}

bool Preprocessor::validate_php_tags(std::string &content)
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

void Preprocessor::merge_php_tags(std::string &content)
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

void Preprocessor::extract_php_code(std::string &content)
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

std::string Preprocessor::get_php_content(const std::string &php_file_path)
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

bool Preprocessor::expand_includes(std::string &content, const std::regex &include_regex)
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

        if (tolower(c) == 'i' && std::regex_match(content.substr(i, INCLUDE_WORD.length()), INCLUDE_WORD_REGEX))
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

    this->processed_content = content;
    return true;
}

bool Preprocessor::process()
{
    std::regex include_regex(this->PHP_INCLUDE_PATTERN, std::regex_constants::icase);

    try
    {
        // this->replace_comments(this->content);
        // this->replace_ml_comments(this->content);
        if (!this->validate_php_tags(this->content))
        {
            throw std::runtime_error("Invalid PHP tags");
        }

        // this->expand_includes(this->content, include_regex);
        this->extract_php_code(this->content);

        this->expand_includes(this->content, include_regex);
        return true;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return false;
    }
}
