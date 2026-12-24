#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>
#include <vector>
#include <sstream>
#include <iostream>
#include <fstream>
#include "colours.hpp"

#include "shared.hpp"
#include "../dep/argcpp/argcpp.hpp"

inline void print_usage() {
    printf("Usage:\nnexa <file> -o <output>\n");
    printf("Flags:\n");
    printf(" --text\n\tReturns the .c as text instead of a file\n");
    printf(" --keep\n\tDoes not remove the .c files\n");
    printf(" --compiler\n\tSpecify a C compiler\n");
}

static bool file_output, text_output, keep_files;
static std::string ccompiler = "gcc";

inline void runcmd(const char *cmd) {
    std::cout << '[' << Colour::Cyan << "RUN" << Control::ColourReset << "] => " << cmd << '\n';
    system(cmd);
}

[[nodiscard]] // make sure the main function's return value wont be ignored! - ilikeminecraft22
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
            if(flag.name == "compiler" && flag.arg.has_value()) {
                ccompiler = flag.arg.value();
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
          std::fstream file(output_file_name + ".c", std::ios::out);
          file << generate(tokens);
        }
        std::string c = ccompiler + ' ' + output_file_name + ".c -o " + output_file_name + " -nostdlib -ffreestanding -no-pie -fno-stack-protector -static";
        runcmd(c.c_str());
        if(!keep_files) {
          std::remove(((std::string)(output_file_name + ".c")).c_str());
        }

    } else if(text_output) {
      std::cout << '\n' << generate(tokens) << '\n';
    } else {
      std::cerr << "SOMETHING WENT WRONG!\n";
      std::exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}
