/**
 * @file Utility.hpp
 * @brief Header file for various utility functions and macros
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once
#include <iostream>
#include <string>

#define UNUSED(x) (void)(x)

#define INT(x) static_cast<int>(x)

#define abstract = 0

#define STDIN_STR_REPR "stdin"
#define STDOUT_STR_REPR "stdout"
#define STDERR_STR_REPR "stderr"

// Prettier console output
#if defined(_WIN32) || defined(_WIN64)
#define IS_WINDOWS 1
#include <windows.h>
inline void enable_terminal_colors()
{
    static bool turned_on = false;
    if (!turned_on)
    {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (GetConsoleMode(hConsole, &mode))
        {
            SetConsoleMode(hConsole, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
        turned_on = true;
    }
}

#else
#define IS_WINDOWS 0
inline void enable_terminal_colors()
{
    // No need to enable colors on non-Windows platforms
    // This is a no-op function
}
#endif

inline std::string color_wrap(const std::string &text, const char *code)
{
    return std::string("\033[") + code + "m" + text + "\033[0m";
}

#define COLOR_RED(x) color_wrap((x), "31")
#define COLOR_GREEN(x) color_wrap((x), "32")
#define COLOR_YELLOW(x) color_wrap((x), "33")
#define COLOR_BLUE(x) color_wrap((x), "34")
#define COLOR_MAGENTA(x) color_wrap((x), "35")
#define COLOR_CYAN(x) color_wrap((x), "36")
#define COLOR_WHITE(x) color_wrap((x), "37")
#define COLOR_BOLD(x) color_wrap((x), "1")

#define WARN(x) std::cerr << COLOR_YELLOW("[WARNING] ") << (x) << std::endl
#define ERROR(x) std::cerr << COLOR_RED("[ERROR] ") << (x) << std::endl
#define DEBUG(x) std::cout << COLOR_CYAN("[DEBUG] ") << (x) << std::endl
#define INFO(x) std::cout << COLOR_BLUE("[INFO] ") << (x) << std::endl
#define SUCCESS(x) std::cout << COLOR_GREEN(x) << std::endl

extern bool global_VERBOSE;

#define VERBOSE_OUT(x)      \
    do                      \
    {                       \
        if (global_VERBOSE) \
        {                   \
            INFO(x);        \
        }                   \
    } while (0)
