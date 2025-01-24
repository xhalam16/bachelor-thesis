#pragma once
#include "preprocessor/core/PreprocessingStrategy.hpp"
#include "scanner/core/LexAnalysisStrategy.hpp"
#include <string>
#include <regex>

class PHPStrategy : public PreprocessingStrategy, public LexAnalysisStrategy<PHPTokenType>
{

    void remove_php_tags(std::string &content);

    std::string get_php_content(const std::string &php_file_path);

    void extract_php_code(std::string &content);

    bool validate_php_tags(std::string &content);

    void merge_php_tags(std::string &content);

    inline bool is_opening_php_tag(const std::string &tag)
    {
        return tag == "<?php" || tag == "<?";
    }

    inline static const std::string PHP_INCLUDE_PATTERN = std::string("include\\s*(?:\"([^\"]*?\\.php)\"") + std::string("|") + std::string("'([^']*?\\.php)\')\\s*;");

    inline static const std::string PHP_TAG_PATTERN = "<\\?php|<\\?|\\?>";

    void expand_includes(std::string &content, const std::regex &include_regex);

public:
    virtual void process(std::string &code) override final;

    virtual const TokenRegexMappingType<PHPTokenType> get_regex_mapping() const override final;
};
