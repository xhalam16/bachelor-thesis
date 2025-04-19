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
#include "utils/ArgParser.hpp"

bool global_VERBOSE = false;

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
void action(const Language src_lang, const std::string &in, const std::string &out)
{
    VERBOSE_OUT("Running program with parameters: " + COLOR_BOLD(in) + " -> " + COLOR_BOLD(out) + ", language: " + COLOR_BOLD(language_to_string(src_lang)) + " -> " + COLOR_BOLD(language_to_string(complement(src_lang))));

    BaseStrategy *strategy = determine_strategy(src_lang);
    PreprocessingStrategy *preproc_strategy = dynamic_cast<PreprocessingStrategy *>(strategy);
    LexAnalysisStrategy<T> *lex_strategy = dynamic_cast<LexAnalysisStrategy<T> *>(strategy);
    ParsingStrategy *parsing_strategy = dynamic_cast<ParsingStrategy *>(strategy);
    SemanticStrategy *semantic_strategy = dynamic_cast<SemanticStrategy *>(strategy);
    CodeGenStrategy *codegen_strategy = dynamic_cast<CodeGenStrategy *>(strategy);

    Preprocessor p(in);
    p.set_strategy(preproc_strategy);
    std::string &processed_content = p.process();

    Scanner<T> scanner;
    scanner.set_strategy(lex_strategy);

    SemanticAnalyzer semantic_analyzer(semantic_strategy);

    Parser<T> parser(scanner, semantic_analyzer, parsing_strategy);
    try
    {
        parser.parse(processed_content);

        SUCCESS("Parsing successful");
    }
    catch (...)
    {
        delete strategy;
        throw;
    }

    // std::cout << parser.get_ast() << std::endl;
    parser.get_ast().printDot("ast.dot");
    GlobalSymbolTable::get_instance().print("gst.txt");

    CodeGenerator *gen = codegen_strategy->get_code_generator(out);

    gen->generate_code(parser.get_ast());

    // parser.destroy_ast();
    delete strategy;
    delete gen;
}

int main(int argc, char *argv[])
{
    enable_terminal_colors();

    ArgParser arg_parser(argc, argv);
    CLIOption input("i", "Input file", "input", STDIN_STR_REPR);
    CLIOption output("o", "Output file", "output", "output.(py|php)");
    CLIOption from("", "Source language, allowed values: PHP / Python (case insensitive)",
                   "from", "Determined from input file");
    CLIOption to("", "Target language, allowed values: PHP / Python (case insensitive)",
                 "to", "Determined from output file");

    to.validator = from.validator = is_supported_lang;
    CLIOption v("v", "Turn on verbose mode", "verbose", std::nullopt, true);
    arg_parser
        .add_argument(input)
        .add_argument(output)
        .add_argument(from)
        .add_argument(to)
        .add_argument(v);

    try
    {
        arg_parser.parse();

        global_VERBOSE = arg_parser.get<bool>(v.name);
        Language source_lang = arg_parser.get<Language>(from.long_name, string_to_language);
        Language target_lang = arg_parser.get<Language>(to.long_name, string_to_language);
        std::string source_file = arg_parser.get<std::string>(input.name);
        std::string dest_file = arg_parser.get<std::string>(output.name);

        validate_languages(source_lang, target_lang, source_file, dest_file);

        if (dest_file == output.default_value.value())
            dest_file = "output" + file_extension(target_lang);

        if (source_lang == Language::PHP)
            action<PHPTokenType>(source_lang, source_file, dest_file);
        else if (source_lang == Language::PYTHON)
            action<PythonTokenType>(source_lang, source_file, dest_file);

        SUCCESS("Transpilation from " + language_to_string(source_lang) + " to " + language_to_string(target_lang) + " completed successfully, check " + COLOR_BOLD(dest_file) + " " + COLOR_GREEN("for result"));
    }
    catch (const std::invalid_argument &e)
    {
        // Arg parsing related error
        ERROR(e.what());
        arg_parser.help(true);
    }
    catch (const GeneralError &e)
    {
        // Transpiler related errors
        ERROR(e.what());
        return INT(e.get_code());
    }
    catch (const std::exception &e)
    {
        // Any other exception, internal error
        // things like bad_alloc, out_of_range, etc.
        ERROR("Internal error: " + std::string(e.what()));
        return INT(ErrorCode::INTERNAL);
    }

    return EXIT_SUCCESS;
}
