/**
 * @file LanguageStrategy.hpp
 * @brief Header file for the LanguageStrategy class
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */

#pragma once
#include "preprocessor/PreprocessingStrategy.hpp"
#include "scanner/LexAnalysisStrategy.hpp"
#include "parser/ParsingStrategy.hpp"
#include "semantics/SemanticStrategy.hpp"
#include "code_generator/CodeGenStrategy.hpp"

/**
 * @class LanguageStrategy
 * @template T - Token type
 * @extends PreprocessingStrategy
 * @extends LexAnalysisStrategy
 * @extends ParsingStrategy
 * @extends SemanticStrategy
 * @extends CodeGenStrategy
 *
 * @brief Common base class for language strategies
 *
 * @details This class serves as a common base class for all language strategies.
 *
 */
template <typename T>
class LanguageStrategy : public PreprocessingStrategy,
                         public LexAnalysisStrategy<T>,
                         public ParsingStrategy,
                         public SemanticStrategy,
                         public CodeGenStrategy
{

public:
    /**
     * @brief Default constructor
     */
    LanguageStrategy() = default;

    /**
     * @brief Default destructor
     *
     *
     * @note virtual
     */
    virtual ~LanguageStrategy() noexcept = default;
};
