#pragma once
#include "Number.h"

#include <string>
#include <string_view>
#include <vector>

namespace Helper
{
	std::string input(const char* output);
	std::vector<std::string_view> lexer(const std::string& operations);
	void validateLexerOrder(const std::vector<std::string_view>& tokens);
	Number parser(const std::vector<std::string_view>& tokens);
};