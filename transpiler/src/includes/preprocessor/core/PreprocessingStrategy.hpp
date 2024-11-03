#pragma once
#include <string>
#include "PreprocessingState.hpp"

class PreprocessingStrategy
{

protected:
    PreprocessingState state;

    void reset_state();

    void set_loading_code_state();

    PreprocessingState get_state() const;

    void set_state(PreprocessingState state);

    std::string file_name;

public:
    std::string file_get_contents(const std::ifstream &file) const;

    void set_file_name(const std::string &file_name);

    virtual void process(std::string &code) = 0;

    virtual ~PreprocessingStrategy() noexcept = default;
};
