#pragma once
#include <string>
#include <fstream>
#include <sstream>
#include <regex>

class Preprocessor
{

    std::string content;
    std::string processed_content;

    std::string file_name;

    bool expand_includes(std::string &content, const std::regex &include_regex);

    void set_content(const std::ifstream &file);

    void remove_php_tags(std::string &content);

    std::string get_php_content(const std::string &php_file_path);

    void extract_php_code(std::string &content);

    bool validate_php_tags(std::string &content);

    void merge_php_tags(std::string &content);

    inline bool is_opening_php_tag(const std::string &tag)
    {
        return tag == "<?php" || tag == "<?";
    }

public:
    Preprocessor(const std::string &fpath);
    Preprocessor(const std::ifstream &file, const std::string &fname);

    bool process();

    void set_content(const std::string &content);

    std::string get_processed_content() const;

    static std::string file_get_contents(const std::ifstream &file);

    inline static const std::string PHP_INCLUDE_PATTERN = std::string("include\\s*(?:\"([^\"]*?\\.php)\"") + std::string("|") + std::string("'([^']*?\\.php)\')\\s*;");

    inline static const std::string PHP_TAG_PATTERN = "<\\?php|<\\?|\\?>";
};
