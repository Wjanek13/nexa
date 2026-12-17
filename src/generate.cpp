#include "shared.hpp"
#include <sstream>

std::string generate(const std::vector<token_t> tokens) {
    std::stringstream output;
    output << "global _start\n_start:\n";
    for (size_t i = 0; i < tokens.size(); ++i) {
        const token_t token = tokens.at(i);
        if (token.type == TokenType::EXIT) {
            if (i + 1 < tokens.size() && tokens.at(i + 1).type == TokenType::INT_LIT) {
                output << "\tmov rax, 60\n";
                output << "\tmov rdi, " << tokens.at(i + 1).value.value() << "\n";
                output << "\tsyscall\n";
            } else {
                std:cerr << "Expected INT_LIT after EXIT\n";
                std::exit(EXIT_FAILURE);
            }
        }
    }
    return output.str();
}
