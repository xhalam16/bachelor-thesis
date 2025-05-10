#pragma once
#include "preprocessor/PreprocessingStrategy.hpp"
#include "scanner/LexAnalysisStrategy.hpp"
#include "parser/ParsingStrategy.hpp"
#include "semantics/SemanticStrategy.hpp"
#include "code_generator/CodeGenStrategy.hpp"

// Only used as a common base class for all strategies
template <typename T>
class LanguageStrategy : public PreprocessingStrategy,
                         public LexAnalysisStrategy<T>,
                         public ParsingStrategy,
                         public SemanticStrategy,
                         public CodeGenStrategy
{

public:
    LanguageStrategy() = default;

    virtual ~LanguageStrategy() noexcept = default;
};
