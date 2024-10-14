#include <iostream>
#include "preprocessor/Preprocessor.hpp"

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    try
    {
        std::string fpath = "test.php";
        Preprocessor p("test.php");

        p.process();

        std::ofstream osOut;
        osOut.open("out.php", std::ios::out);

        osOut << p.get_processed_content() << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
