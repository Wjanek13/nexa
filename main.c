#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>

typedef enum {
  FUNCTION = 0,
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
  LITERAL,
  LPAREN,
  RPAREN,
  LBRACK,
  RBRACK,
} TOKEN;

typedef struct {
  TOKEN token_id;
  char data[128];
} token_t;

void print_usage() {
    printf("Usage:\nnexa <file>");
}

bool file_exists(char *filename) {
    return access(filename, F_OK) == 0;
}

int main(int argc, char **argv) {
    const int char_buf = 100;

    if (argc < 2) {
        print_usage();
        return 0;
    }

    if(!file_exists(argv[1])) {
        printf("File not found: %s\n", argv[1]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    char file_content[char_buf];
    while(fgets(file_content, char_buf, file)) {
        printf("%s", file_content);
    }

    return 0;
}
