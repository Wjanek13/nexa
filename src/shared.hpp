#pragma once
#include <optional>
#include <string>
#include <vector>

typedef enum {
  FUNCTION = 0,
  RETURN,
  EXIT,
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
  ELIF,
  COMMA,
  ADD,
  SUBTRACT,
  DIVIDE,
  MULTIPLY,
  MODULO,
  STR_LITERAL
} TokenType;

typedef struct {
  TokenType type;
  std::optional<std::string> value;
} token_t;

std::vector<token_t> tokenize(std::string& str);
std::string generate(const std::vector<token_t> tokens);
