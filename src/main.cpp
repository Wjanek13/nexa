#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>
#include <vector>
#include <sstream>
#include <iostream>
#include <fstream>

#include "shared.hpp"

inline void print_usage() {
    printf("Usage:\nnexa <file>\n");
}

[[noreturn]]
static inline void invalid_options_error() {
  std::cout << "INVALID COMPILATION OPTIONS\n";
  std::exit(1);
}

static bool file_output, text_output, keep_files;

int main(int argc, char **argv) {
    if (argc < 4) {
        print_usage();
        return EXIT_FAILURE;
    }

    std::string input_file_name = argv[1], output_file_name = argv[3];

    std::string options = argv[2];
    if(options[0] != '-')
      invalid_options_error();
    options.erase(0, 1);
    for(const auto &c : options) {
      if(c == 'o')
        file_output = true;
      else if(c == 't')
        text_output = true;
      else if(c == 'k')
        keep_files = true;
    }
    if(file_output && text_output)
      invalid_options_error();

    std::string contents;

    {
        std::stringstream contents_stream;
        std::fstream input(input_file_name, std::ios::in);
        contents_stream << input.rdbuf();
        contents = contents_stream.str();
    }

    std::vector<token_t> tokens = tokenize(contents);

    if(file_output) {
        {
          std::fstream file(output_file_name + ".asm", std::ios::out);
          file << generate(tokens);
        }
        std::string nasm = "nasm -felf64 " + output_file_name + ".asm -o " + output_file_name + ".o";
        std::string ld = "ld -s -z max-page-size=0x1000 -o " +
                 output_file_name + " " +
                 output_file_name + ".o";
        std::cout << "[RUN] " << nasm << '\n';
        system(nasm.c_str());
        std::cout << "[RUN] " << ld << '\n';
        system(ld.c_str());

        if(!keep_files) {
          std::remove(((std::string)(output_file_name + ".asm")).c_str());
          std::remove(((std::string)(output_file_name + ".o")).c_str());
        }

    } else if(text_output) {
      std::cout << '\n' << generate(tokens) << '\n';
    } else {
      std::cout << "SOMETHING WENT WRONG!\n";
      std::exit(1);
    }



    return EXIT_SUCCESS;
}
