#include <string>

#ifndef SLANG_COLOR_H

static inline std::string padding(unsigned int count) {
    return std::string(count, ' ');
}

namespace Color {
    // TODO: Add more colors.
    std::string fg_black(std::string input) {
        return "\033[1;30m" + input + "\033[0m";
    }

    std::string fg_red(std::string input) {
        return "\033[1;31m" + input + "\033[0m";
    }

    std::string fg_green(std::string input) {
        return "\033[1;32m" + input + "\033[0m";
    }

    std::string fg_yellow(std::string input) {
        return "\033[1;33m" + input + "\033[0m";
    }

    std::string fg_blue(std::string input) {
        return "\033[1;34m" + input + "\033[0m";
    }

    std::string fg_purple(std::string input) {
        return "\033[1;35m" + input + "\033[0m";
    }

    std::string fg_cyan(std::string input) {
        return "\033[1;36m" + input + "\033[0m";
    }

    std::string fg_white(std::string input) {
        return "\033[1;37m" + input + "\033[0m";
    }
};

#define SLANG_COLOR_H
#endif