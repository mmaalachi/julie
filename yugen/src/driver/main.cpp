#include <print>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <sstream>

#include "lexer/lexer.hpp"

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::println(std::cerr,
            "must have an input file e.g. <source.yn> with no extra flags rn");
        return 1;
    }

    std::filesystem::path file_name = argv[1];

    if (file_name.extension() != ".yn")
    {
        std::println(std::cerr, "file must end in '.yn' format");
        return 1;
    }

    std::ifstream file(file_name);

    if (!file.is_open())
    {
        std::println(std::cerr, "file failed to open");
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    std::string contents = buffer.str();

    Analyzer::Lexer lexer(contents);
    auto tokens = lexer.tokenize();

    for (const auto& token : tokens)
    {
        std::println("{}:{}    {:<18} '{}'",
            token.location.line,
            token.location.column,
            Analyzer::to_string(token.kind),
            token.character);
    }

    return 0;
}
