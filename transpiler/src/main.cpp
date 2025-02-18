#include <iostream>
#include "preprocessor/Preprocessor.hpp"
#include "scanner/Scanner.hpp"
#include "languages/Language.hpp"
#include "preprocessor/PreprocessingStrategy.hpp"
#include "languages/strategies/PHPStrategy.hpp"
#include "languages/strategies/PythonStrategy.hpp"
#include "parser/Parser.hpp"
#include "parser/grammar/Grammar.hpp"

void *determine_strategy(const Language srcLang)
{
    switch (srcLang)
    {
    case Language::PHP:
        return new PHPStrategy();
    case Language::PYTHON:
        return new PythonStrategy();
    default:
        throw std::invalid_argument("Unsupported language");
    }
}

template <typename T>
void action(const Language src_lang, const std::string &fpath)
{
    void *strategy = determine_strategy(src_lang);
    PreprocessingStrategy *preproc_strategy = static_cast<PreprocessingStrategy *>(strategy);
    LexAnalysisStrategy<T> *lex_strategy = dynamic_cast<LexAnalysisStrategy<T> *>(preproc_strategy);
    ParsingStrategy *parsing_strategy = dynamic_cast<ParsingStrategy *>(preproc_strategy);

    Preprocessor p(fpath);
    p.set_strategy(preproc_strategy);
    std::string &processed_content = p.process();

    Scanner<T> scanner;
    scanner.set_strategy(lex_strategy);

    // Token<T> t;
    // do
    // {
    //     t = scanner.next_token();
    //     std::cout << t << std::endl;
    //     // std::cout << t.get_value() << std::endl;
    // } while (t != T::T_EOF);

    // todo: place this into parsing strategy

    const std::string S = "Program";
    Parser<T> parser(scanner, parsing_strategy);
    bool result = parser.parse(processed_content);
    std::cout << "Parsing result:" << result << std::endl;
    // std::cout << parser.get_ast() << std::endl;
    parser.get_ast().printDot("ast.dot");
}

int main(int argc, char *argv[])
{
    const Language source_lang = Language::PHP;
    const Language target_lang = Language::PYTHON;

    try
    {
        std::string fpath = "test.test.php";
        if (source_lang == Language::PHP)
        {
            action<PHPTokenType>(source_lang, fpath);
        }
        // else if (source_lang == Language::PYTHON)
        // {
        //     // action<PythonTokenType>(source_lang, fpath);
        // }

        // delete strategy;
        // Parser<PHPTokenType> p(scanner, g);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
