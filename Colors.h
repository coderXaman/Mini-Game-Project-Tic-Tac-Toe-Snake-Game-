#ifndef COLORS_H
#define COLORS_H

#include <string>

// Define console colors. Since they are const, they have internal linkage by default.
// This is perfect for inclusion in multiple translation units.
const std::string ANSI_RESET   = "\033[0m";
const std::string ANSI_BOLD    = "\033[1m";
const std::string ANSI_RED     = "\033[1;31m";
const std::string ANSI_GREEN   = "\033[1;32m";
const std::string ANSI_YELLOW  = "\033[1;33m";
const std::string ANSI_BLUE    = "\033[1;34m";
const std::string ANSI_CYAN    = "\033[1;36m";
const std::string ANSI_MAGENTA = "\033[1;35m";

#endif // COLORS_H
