#include <iostream>
#include "preprocessor/Preprocessor.hpp"
#include "scanner/Scanner.hpp"

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    try
    {
        std::string fpath = "test.php";
        Preprocessor p("test.php");

        p.process();

        Scanner scanner(p.get_processed_content(), TokenRegexMap::mapping);

        Token t;
        do
        {
            t = scanner.nextToken();
            std::cout << t << std::endl;
        } while (t != T_EOF);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
