#include <iostream>
#include "preprocessor/Preprocessor.hpp"
#include "scanner/Scanner.hpp"
#include "languages/Language.hpp"
#include "preprocessor/PreprocessingStrategy.hpp"
#include "languages/strategies/PHPStrategy.hpp"
#include "languages/strategies/PythonStrategy.hpp"
#include "parser/Parser.hpp"
#include "parser/grammar/Grammar.hpp"
#include "code_generator/PythonCodeGenerator.hpp"
#include "code_generator/CodeGenStrategy.hpp"
#include "languages/strategies/core/BaseStrategy.hpp"

BaseStrategy *determine_strategy(const Language srcLang)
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
    BaseStrategy *strategy = determine_strategy(src_lang);
    PreprocessingStrategy *preproc_strategy = dynamic_cast<PreprocessingStrategy *>(strategy);
    LexAnalysisStrategy<T> *lex_strategy = dynamic_cast<LexAnalysisStrategy<T> *>(strategy);
    ParsingStrategy *parsing_strategy = dynamic_cast<ParsingStrategy *>(strategy);
    SemanticStrategy *semantic_strategy = dynamic_cast<SemanticStrategy *>(strategy);
    CodeGenStrategy *codegen_strategy = dynamic_cast<CodeGenStrategy *>(strategy);

    Preprocessor p(fpath);
    p.set_strategy(preproc_strategy);
    std::string &processed_content = p.process();

    Scanner<T> scanner;
    scanner.set_strategy(lex_strategy);

    SemanticAnalyzer semantic_analyzer(semantic_strategy);

    Parser<T> parser(scanner, semantic_analyzer, parsing_strategy);
    try
    {
        bool result = parser.parse(processed_content);

        if (!result)
        {
            throw std::runtime_error("Parsing failed");
        }
        std::cout << "Parsing result:" << result << std::endl;
    }
    catch (...)
    {
        delete strategy;
        throw;
    }

    // std::cout << parser.get_ast() << std::endl;
    parser.get_ast().printDot("ast.dot");
    GlobalSymbolTable::get_instance().print("gst.txt");

    std::string file_extension = src_lang == Language::PHP ? ".py" : ".php";
    CodeGenerator *gen = codegen_strategy->get_code_generator("output" + file_extension);

    gen->generate_code(parser.get_ast());

    // parser.destroy_ast();
    delete strategy;
    delete gen;
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    const Language source_lang = Language::PHP;
    // const Language target_lang = Language::PHP;

    try
    {
        std::string fpath = "test.test.php";
        if (source_lang == Language::PHP)
        {
            action<PHPTokenType>(source_lang, "output.php");
        }
        else if (source_lang == Language::PYTHON)
        {
            action<PythonTokenType>(source_lang, "output.py");
        }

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
