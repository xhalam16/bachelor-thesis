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

    Scanner<T> scanner;
    scanner.set_strategy(lex_strategy);

    // Token<T> t;
    // do
    // {
    //     t = scanner.next_token();
    //     std::cout << t << std::endl;
    //     // std::cout << t.get_value() << std::endl;
    // } while (t != T::T_EOF);

    const std::string S = "Program";
    Grammar g("../design/Sub(PHP)rules.txt", S);
    Parser<T> parser(scanner, g);
    std::cout << parser.parse(processed_content) << std::endl;
    // std::map<std::string, bool> s = g.Empty();

    // for (const auto &pair : s)
    // {
    //     std::cout << pair.first << ": " << pair.second << std::endl;
    // }

    // std::map<std::string, std::set<std::string>> empty = g.First();
    // std::cout << "Terminal symbols: ";
    // for (const auto &symbol : g.terminals())
    // {
    //     std::cout << symbol << " ";
    // }
    // std::cout << std::endl;
    // for (const auto &pair : empty)
    // {
    //     std::cout << pair.first << ": {";
    //     for (const auto &symbol : pair.second)
    //     {
    //         std::cout << symbol << ",";
    //     }
    //     std::cout << "}" << std::endl;
    // }
    // std::set<std::string> s = g.first({"AccessModifier"});
    // for (const auto &symbol : s)
    // {
    //     std::cout << symbol << " ";
    // }
    // std::cout << g.is_terminal("public") << std::endl;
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
        std::cerr << static_cast<const char *>(e.what()) << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
