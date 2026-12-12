#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>
#include <vector>
#include <optional>
#include <sstream>
#include <iostream>
#include <cctype>
#include <fstream>

typedef enum {
  FUNCTION = 0,
  RETURN,
  VARIABLE_CONST,
  VARIABLE_MUT,
  IF,
  LOOP,
  FOR,
  OPEN_SCOPE,
  CLOSE_SCOPE,
  INITIALIZER,
  IN,
  EQUALS,
  FAT_ARROW,
  INT_LIT,
  LPAREN,
  RPAREN,
  LBRACK,
  RBRACK,
  ELSE,
  ELIF
} TokenType;

typedef struct {
  TokenType type;
  std::optional<std::string> value;
} token_t;

void print_usage() {
    printf("Usage:\nnexa <file>\n");
}

std::vector<token_t> tokenize(std::string& str) {
    std::vector<token_t> tokens;
    std::string buf;

    for (size_t i = 0; i < str.length(); i++) {
        char c = str.at(i);

        if (c == '/' && i + 1 < str.length() && str[i + 1] == '/') {
            while (i < str.length() && str[i] != '\n') {
                i++;
            }
            continue;
        }

        if (c == '/' && i + 1 < str.length() && str[i + 1] == '*') {
            i += 2;

            while (i + 1 < str.length()) {
                if (str[i] == '*' && str[i + 1] == '/') {
                    i++;
                    break;
                }
                i++;
            }

            continue;
        }

        if (c == '=') {
            if (i + 1 < str.length() && str[i + 1] == '>') {
                tokens.push_back({.type = TokenType::FAT_ARROW, .value = ""});
                i++;
                continue;
            } else {
                tokens.push_back({.type = TokenType::EQUALS, .value = ""});
                continue;
            }
        }

        if (c == '(') {
            tokens.push_back({.type = TokenType::LPAREN, .value = ""});
        }
        else if (c == ')') {
            tokens.push_back({.type = TokenType::RPAREN, .value = ""});
        }
        else if (c == '{') {
            tokens.push_back({.type = TokenType::OPEN_SCOPE, .value = ""});
        }
        else if (c == '}') {
            tokens.push_back({.type = TokenType::CLOSE_SCOPE, .value = ""});
        }
        else if (c == '[') {
            tokens.push_back({.type = TokenType::LBRACK, .value = ""});
        }
        else if (c == ']') {
            tokens.push_back({.type = TokenType::RBRACK, .value = ""});
        }
        else if(std::isalpha(c)) {
            buf.push_back(c);
            i++;
            while (i < str.length() && std::isalnum(str.at(i))) {
                buf.push_back(str.at(i));
                i++;
            }
            i--;
            if (buf == "return") {
                tokens.push_back({.type = TokenType::RETURN, .value=""});
                buf.clear();
                continue;
            } else if (buf == "if") {
                tokens.push_back({.type = TokenType::IF, .value=""});
                buf.clear();
                continue;
            } else if (buf == "fn") {
                tokens.push_back({.type = TokenType::FUNCTION, .value=""});
                buf.clear();
                continue;
            } else if (buf == "loop") {
                tokens.push_back({.type = TokenType::LOOP, .value=""});
                buf.clear();
                continue;
            } else if (buf == "for") {
                tokens.push_back({.type = TokenType::FOR, .value=""});
                buf.clear();
                continue;
            } else if (buf == "let") {
                tokens.push_back({.type = TokenType::VARIABLE_CONST, .value=""});
                buf.clear();
                continue;
            } else if (buf == "var") {
                tokens.push_back({.type = TokenType::VARIABLE_MUT, .value=""});
                buf.clear();
                continue;
            } else if (buf == "in") {
                tokens.push_back({.type = TokenType::IN, .value=""});
                buf.clear();
                continue;
            } else {
                tokens.push_back({.type = TokenType::INITIALIZER, .value=buf});
                buf.clear();
                continue;
            }
        }
        else if (std::isdigit(c)) {
            buf.push_back(c);
            i++;
            while (i < str.length() && std::isalnum(str.at(i))) {
                buf.push_back(str.at(i));
                i++;
            }
            i--;
            tokens.push_back({.type = TokenType::INT_LIT, .value = buf});
            buf.clear();
        }
        else if (std::isspace(c)) {
            continue;
        }
    }
    return tokens;
}

std::string tokens_to_asm(const std::vector<token_t> tokens) {
    std::stringstream output;
    output << "global _start\n_start:\n";
    for (size_t i = 0; i < tokens.size(); ++i) {
        const token_t token = tokens.at(i);
        if (token.type == TokenType::RETURN) {
            if (i + 1 < tokens.size() && tokens.at(i + 1).type == TokenType::INT_LIT) { // TODO: add an else statement with the error that the next token should be an int
                output << "\tmov rax, 60\n";
                output << "\tmov rdi, " << tokens.at(i + 1).value.value() << "\n";
                output << "\tsyscall\n";
            }
        }
    }
    return output.str();
}

int main(int argc, char **argv) {
    if (argc < 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    std::string contents;

    {
        std::stringstream contents_stream;
        std::fstream input(argv[1], std::ios::in);
        contents_stream << input.rdbuf();
        contents = contents_stream.str();
    }

    std::vector<token_t> tokens = tokenize(contents);

    {
        std::fstream file("out.asm", std::ios::out);
        file << tokens_to_asm(tokens);
    }

    system("nasm -felf64 out.asm");
    system("ld -o out out.o");

    return EXIT_SUCCESS;
}
