#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>
#include <vector>
#include <optional>
#include <sstream>
#include <iostream>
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
  NAME,
  IN,
  EQUALS,
  FAT_ARROW,
  INT_LIT,
  LPAREN,
  RPAREN,
  LBRACK,
  RBRACK,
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
        if(std::isalpha(c)) {
            buf.push_back(c);
            i++;
            while (std::isalnum(str.at(i))) {
                buf.push_back(str.at(i));
                i++;
            }
            i--;
            if (buf == "return") {
                tokens.push_back({.type = TokenType::RETURN, .value=""});
                buf.clear();
                continue;
            } else {
                std::cerr << "Not implemented\n";
                exit(EXIT_FAILURE);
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

    std::vector<token_t> thing = tokenize(contents);
    std::cout << thing.size() << "\n";

    for (token_t token : thing) {
        std::cout << token.type << " " << (std::string)token.value.value_or("") << "\n";
    }

    return 0;
}
