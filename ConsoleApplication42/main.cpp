#include <iostream>
#include "Number.h"
#include "Helper.h"

int main()
{
    while (true)
    {
        try
        {
            std::string input = Helper::input("Enter operations: ");
            if (input == "e" or input == "E") return 1;

            std::vector<std::string_view> tokens = Helper::lexer(input);
 
            std::cout << "Tokens: " << std::endl;
            for (auto& token : tokens)
            {
                std::cout << token << std::endl;
            }
            std::cout << std::endl;

            Number results = Helper::parser(tokens);
            std::cout << "Results: " << results << std::endl;
            std::cout << std::endl;
        }
        catch (const std::exception& error)
        {
            std::cout << "Error: " << error.what() << std::endl;
        }
    }

    return 0;
}
