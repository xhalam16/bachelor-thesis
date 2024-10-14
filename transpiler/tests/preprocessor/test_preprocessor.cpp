#include <iostream>
#include "preprocessor/Preprocessor.hpp"

int main(int argc, char *argv[])
{
    Preprocessor p(argv[1]);
    p.process();

    return EXIT_SUCCESS;
}
