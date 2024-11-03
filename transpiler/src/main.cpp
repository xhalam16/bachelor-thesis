#include <iostream>
#include "preprocessor/Preprocessor.hpp"
#include "scanner/Scanner.hpp"
#include "languages/Language.hpp"
#include "preprocessor/core/PreprocessingStrategy.hpp"
#include "languages/strategies/PHPStrategy.hpp"
#include "languages/strategies/PythonStrategy.hpp"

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

int main(int argc, char *argv[])
{
    const Language source_lang = Language::PHP;
    const Language target_lang = Language::PYTHON;

    try
    {
        std::string fpath = "test.php";

        void *strategy = determine_strategy(source_lang);
        PreprocessingStrategy *preproc_strategy = static_cast<PreprocessingStrategy *>(strategy);
        LexAnalysisStrategy *lex_strategy = dynamic_cast<LexAnalysisStrategy *>(preproc_strategy);

        Preprocessor p(fpath);
        p.set_strategy(preproc_strategy);
        std::string &processed_content = p.process();

        Scanner scanner(processed_content);
        scanner.set_strategy(lex_strategy);

        Token t;
        do
        {
            t = scanner.next_token();
            std::cout << t << std::endl;
        } while (t != T_EOF);

        // delete strategy;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
