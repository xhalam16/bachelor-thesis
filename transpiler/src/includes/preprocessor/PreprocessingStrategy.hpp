#pragma once
#include <string>
#include "utils/Utility.hpp"

class PreprocessingStrategy
{

protected:
    enum class PreprocessingState
    {
        IN_STRING,
        IN_SINGLE_LINE_COMMENT,
        IN_MULTI_LINE_COMMENT,
        LOADING_CODE,

        INITIAL
    };

    PreprocessingState state;

    void reset_state();

    void set_loading_code_state();

    PreprocessingState get_state() const;

    void set_state(PreprocessingState state);

    std::string file_name;

public:
    std::string file_get_contents(const std::istream &file) const;

    void set_file_name(const std::string &file_name);

    virtual void process(std::string &code) abstract;

    virtual ~PreprocessingStrategy() noexcept = default;
};
