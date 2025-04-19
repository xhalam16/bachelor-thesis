#pragma once
#include "exceptions/Exceptions.hpp"
#include "utils/StrUtils.hpp"
#include "utils/Utility.hpp"

enum class Language
{
    PHP,
    PYTHON,

    ERROR
};

static inline std::string language_to_string(Language lang)
{
    switch (lang)
    {
    case Language::PHP:
        return "PHP";
    case Language::PYTHON:
        return "Python";
    default:
        return "Unknown";
    }
}

static inline Language string_to_language(const std::string &lang_str)
{
    std::string to_lower = lang_str;
    StrUtils::to_lower(to_lower);

    if (to_lower == "php")
        return Language::PHP;
    else if (to_lower == "python")
        return Language::PYTHON;
    else
        return Language::ERROR;
}

static inline Language complement(Language lang)
{
    switch (lang)
    {
    case Language::PHP:
        return Language::PYTHON;
    case Language::PYTHON:
        return Language::PHP;
    default:
        throw GeneralError("Unknown language");
    }
}

static inline std::string file_extension(Language lang)
{
    switch (lang)
    {
    case Language::PHP:
        return ".php";
    case Language::PYTHON:
        return ".py";
    default:
        throw GeneralError("Unknown language");
    }
}

static inline Language lang_from_file_name(const std::string &fname)
{
    std::vector<Language> possible = {Language::PHP, Language::PYTHON};

    for (const Language &l : possible)
    {
        if (StrUtils::ends_with(fname, file_extension(l)))
        {
            return l;
        }
    }

    return Language::ERROR;
}

static inline void set_lang(Language &src, Language to)
{

    src = to;
}

static inline void validate_languages(Language &src_lang, Language &target_lang,
                                      const std::string &src_file,
                                      const std::string &dst_file)
{

    Language lang_from_src_file = lang_from_file_name(src_file);
    Language lang_from_dst_file = lang_from_file_name(dst_file);

    if (src_lang == Language::ERROR && target_lang == Language::ERROR &&
        lang_from_src_file == Language::ERROR && lang_from_dst_file == Language::ERROR)
    {
        throw std::invalid_argument("No way to determine source and target languages");
    }

    // if (lang_from_src_file == Language::ERROR && src_lang == Language::ERROR)
    // {
    //     throw std::invalid_argument("No way to determine source language");
    // }

    // if (lang_from_dst_file == Language::ERROR && target_lang == Language::ERROR)
    // {
    //     throw std::invalid_argument("No way to determine target language");
    // }

    if (lang_from_src_file != src_lang)
    {
        if (lang_from_src_file != Language::ERROR && src_lang != Language::ERROR)
        {
            throw std::invalid_argument("Source language does not match file extension");
        }
        else if (lang_from_src_file != Language::ERROR)
        {
            // src_lang = lang_from_src_file;
            set_lang(src_lang, lang_from_src_file);
        }
    }

    if (lang_from_dst_file != target_lang)
    {
        if (lang_from_dst_file != Language::ERROR && target_lang != Language::ERROR)
        {
            throw std::invalid_argument("Target language does not match file extension");
        }
        else if (lang_from_dst_file != Language::ERROR)
        {
            // target_lang = lang_from_dst_file;
            set_lang(target_lang, lang_from_dst_file);
        }
    }

    if (src_lang == Language::ERROR)
    {
        set_lang(src_lang, complement(target_lang));
    }
    else if (target_lang == Language::ERROR)
    {
        // target_lang = complement(src_lang);
        set_lang(target_lang, complement(src_lang));
    }

    if (src_lang == target_lang)
    {
        throw std::invalid_argument("Source and target languages are identical");
    }
}

static inline bool is_supported_lang(const std::string &lang)
{
    return string_to_language(lang) != Language::ERROR;
}
