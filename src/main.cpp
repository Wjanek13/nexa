#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>
#include <vector>
#include <sstream>
#include <iostream>
#include <fstream>

#include "shared.hpp"
#include "../dep/argcpp/argcpp.hpp"

inline void print_usage() {
    printf("Usage:\nnexa <file> -o <output>\n");
    printf("Flags:\n");
    printf(" --text\n\tReturns the .asm as text instead of a file\n");
    printf(" --keep\n\tDoes not remove the object and the .asm files\n");
}

[[noreturn]]
static inline void invalid_options_error() {
  std::cout << "INVALID COMPILATION OPTIONS\n";
  std::exit(1);
}

static bool file_output, text_output, keep_files;

int main(int argc, char **argv) {
    if (argc == 1) {
        print_usage();
        return EXIT_FAILURE;
    }
    file_output = true;
    std::string input_file_name;
    std::string output_file_name;
    std::vector<Flag> flags = process(argc, argv);
    for(Flag flag : flags) {
        if(flag.type == FlagType::Single) {
            input_file_name = flag.name;
        }
        if(flag.type == FlagType::Long) {
            if(flag.name == "text") {
                text_output = true;
                file_output = false;
            }
            if (flag.name == "keep") {
               keep_files = true;
            }
        }
        if(flag.type == FlagType::Short) {
            if (flag.name == "o") {
                output_file_name = flag.arg.value();
            }
            if (flag.name == "f") {
                input_file_name = flag.arg.value();
            }
        }
    }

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
