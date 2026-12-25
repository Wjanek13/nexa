#include <string>
#include <iostream>

using cstring = const char *;
using colour = const char *;
using textdata = const char *;

namespace Colour {
    // Cant forget the useful stuff

    // Foreground colours
    // Regular colours
    constexpr colour Black     = "\033[30m";
    constexpr colour Green     = "\033[32m";
    constexpr colour Blue      = "\033[34m";
    constexpr colour Red       = "\033[31m";
    constexpr colour Yellow    = "\033[33m";
    constexpr colour Violet    = "\033[35m";
    constexpr colour Brown     = "\033[38;5;94m";
    constexpr colour Orange    = "\033[38;5;208m";
    constexpr colour Pink      = "\033[38;5;213m";
    constexpr colour Cyan      = "\033[36m";
    constexpr colour Maroon    = "\033[38;5;88m";
    constexpr colour Gray      = "\033[90m";
    constexpr colour DarkGray  = "\033[90m";
    constexpr colour White     = "\033[97m";
    constexpr colour DarkBlue  = "\033[38;5;18m";

    // Bold colours
    constexpr colour BoldBlack     = "\033[1;30m";
    constexpr colour BoldGreen     = "\033[1;32m";
    constexpr colour BoldBlue      = "\033[1;34m";
    constexpr colour BoldRed       = "\033[1;31m";
    constexpr colour BoldYellow    = "\033[1;33m";
    constexpr colour BoldViolet    = "\033[1;35m";
    constexpr colour BoldBrown     = "\033[1;38;5;94m";
    constexpr colour BoldOrange    = "\033[1;38;5;208m";
    constexpr colour BoldPink      = "\033[1;38;5;213m";
    constexpr colour BoldCyan      = "\033[1;36m";
    constexpr colour BoldMaroon    = "\033[1;38;5;88m";
    constexpr colour BoldGray      = "\033[1;90m";
    constexpr colour BoldDarkGray  = "\033[1;90m";
    constexpr colour BoldWhite     = "\033[1;97m";
    constexpr colour BoldDarkBlue  = "\033[1;38;5;18m";

    // Background colours
    constexpr colour BgBlack     = "\033[40m";
    constexpr colour BgRed       = "\033[41m";
    constexpr colour BgGreen     = "\033[42m";
    constexpr colour BgYellow    = "\033[43m";
    constexpr colour BgBlue      = "\033[44m";
    constexpr colour BgViolet    = "\033[45m";
    constexpr colour BgCyan      = "\033[46m";
    constexpr colour BgWhite     = "\033[47m";

    // Bright background colours
    constexpr colour BgDarkGray     = "\033[100m";
    constexpr colour BgBrightRed    = "\033[101m";
    constexpr colour BgBrightGreen  = "\033[102m";
    constexpr colour BgBrightYellow = "\033[103m";
    constexpr colour BgBrightBlue   = "\033[104m";
    constexpr colour BgBrightViolet = "\033[105m";
    constexpr colour BgBrightCyan   = "\033[106m";
    constexpr colour BgBrightWhite  = "\033[107m";

    // 256-colour backgrounds
    constexpr colour BgBrown    = "\033[48;5;94m";
    constexpr colour BgOrange   = "\033[48;5;208m";
    constexpr colour BgPink     = "\033[48;5;213m";
    constexpr colour BgMaroon   = "\033[48;5;88m";
    constexpr colour BgDarkBlue = "\033[48;5;18m";

    inline std::string RGB(int r, int g, int b) {
        return "\033[38;2;" + std::to_string(r) + ";" +
               std::to_string(g) + ";" + std::to_string(b) + "m";
    }

    inline std::string BgRGB(int r, int g, int b) {
        return "\033[48;2;" + std::to_string(r) + ";" +
               std::to_string(g) + ";" + std::to_string(b) + "m";
    }
}

namespace Control {
  constexpr textdata Clear = "\033[2J";
  constexpr textdata CursorHome = "\033[H";
  constexpr textdata ClearScreen = "\033[2J\033[H";
  constexpr textdata Open = "\033[";
  constexpr textdata Close = "m";
  constexpr textdata ColourReset = "\033[0m";
  constexpr textdata Foreground = "38;2;";
  constexpr textdata Background = "48;2;";
  constexpr textdata CursorHide = "\033[?25l";
  constexpr textdata CursorShow = "\033[?25h";
  inline void EnterAlternateBuffer() {
    std::cout << Control::Open << "?1049h";
  }
  inline void ExitAlternateBuffer() {
    std::cout << Control::Open << "?1049l";
  }
}

[[noreturn]]
inline void error(const std::string& s) {
    std::cerr << '[' << Colour::Red << "ERROR" << Control::ColourReset << "] => " << s;
    std::exit(1);
}