#include "Helper.h"

#include <iostream>
#include <stdexcept>
#include <format>
#include <iterator>

std::string Helper::input(const char* output)
{
    std::string input;

    std::cout << output;
    std::getline(std::cin, input);

    return input;
}
std::vector<std::string_view> Helper::lexer(const std::string& operations)
{
    std::vector<std::string_view> tokens;
    bool shouldContinue = true;
    std::string_view view = operations;

    auto getToken = [&shouldContinue] (std::string_view& input) -> std::string_view
    {
        while (!input.empty() && (input.front() == ' ' || input.front() == '\t'))
            input.remove_prefix(1);

        std::string_view token;

        if (input.empty())
        {
            shouldContinue = false;
            return {};
        }

        if (!std::isdigit(input[0]))
        {
            token = input.substr(0, 1);
            input.remove_prefix(1);
            return token;
        }

        auto it = std::find_if(input.begin(), input.end(), [](char c) {return !std::isdigit(c); });
        if (it == input.end())
        {
            shouldContinue = false;
            token = input;
            input = {};
            return token;
        }

        Number pos = std::distance(input.begin(), it);
        token = input.substr(0, pos.get());
        input.remove_prefix(pos.get());
        return token;
    };

    while (shouldContinue)
    {
        std::string_view token = getToken(view);
        if (!token.empty())
        {
            tokens.push_back(token);
        }
    }

    return tokens;
}
void Helper::validateLexerOrder(const std::vector<std::string_view>& tokens)
{
    if (tokens.size() == 0)
    {
        throw std::runtime_error("You inputed nothing");
    }

    bool possibleDigit = false;

    for (auto& token : tokens)
    {
        if (possibleDigit)
        {
            possibleDigit = !possibleDigit;
            if (std::isdigit(token[0]))
            {
                throw std::runtime_error("Missing an operator between number");
            }

            continue;
        }

        possibleDigit = std::isdigit(token[0]);
    }
}
Number Helper::parser(const std::vector<std::string_view>& tokens)
{
    Helper::validateLexerOrder(tokens);

    Number sum = 0;
    Number state = 1;

    auto strict_stoll = [] (const std::string_view& token) -> Number
    {
        try
        {
            std::size_t bytes;
            Number results = std::stoll(token.data(), &bytes);

            if (bytes != token.size())
            {
                throw std::runtime_error(std::format("Invalid part of the number '{}'", token.substr(bytes)));
            }

            return results;
        }
        catch (...)
        {
            throw std::runtime_error(std::format("Invalid number '{}'", token));
        }
    };

    for (auto& token : tokens)
    {
        if (token == "-")
        {
            state = -state;
            continue;
        }
        else if (token == "+")
        {
            continue;
        }
        else if (token.size() == 1 and !std::isdigit(token[0]))
        {
            throw std::runtime_error(std::format("Unknown operator '{}'", token[0]));
        }

        sum += strict_stoll(token) * state;
        state = 1;
    }
    if (tokens.back() == "+")
    {
        throw std::runtime_error("You have the operator '+' with nothing after");
    }
    else if (tokens.back() == "-")
    {
        throw std::runtime_error("You have the operator '-' with nothing after");
    }

    return sum;
}
