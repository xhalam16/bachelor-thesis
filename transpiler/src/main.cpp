#include <iostream>
#include "preprocessor/Preprocessor.hpp"
#include "scanner/Scanner.hpp"
#include "languages/Language.hpp"
#include "preprocessor/core/PreprocessingStrategy.hpp"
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

    Preprocessor p(fpath);
    p.set_strategy(preproc_strategy);
    std::string &processed_content = p.process();

    Scanner<T> scanner(processed_content);
    scanner.set_strategy(lex_strategy);

    Token<T> t;
    do
    {
        t = scanner.next_token();
        std::cout << t << std::endl;
        // std::cout << t.get_value() << std::endl;
    } while (t != T::T_EOF);

    Parser<T> parser(scanner);
}

int main(int argc, char *argv[])
{
    const Language source_lang = Language::PHP;
    const Language target_lang = Language::PYTHON;

    try
    {
        // std::string fpath = "test.php";
        // if (source_lang == Language::PHP)
        // {
        //     action<PHPTokenType>(source_lang, fpath);
        // }
        // else if (source_lang == Language::PYTHON)
        // {
        //     // action<PythonTokenType>(source_lang, fpath);
        // }

        // delete strategy;
        Grammar g("../design/Sub(PHP)rules.txt", "Program");
        LL1_Table table = g.get_LL1_table();
        table.to_pdf("LL1_table");
    }
    catch (const std::exception &e)
    {
        std::cerr << static_cast<const char *>(e.what()) << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
