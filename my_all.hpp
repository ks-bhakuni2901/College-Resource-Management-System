#pragma once

// Standard I/O
#include <iostream>
#include <iomanip>
#include <sstream>

// Strings
#include <string>
#include <cstring>
#include <cctype>

// Smart pointers
#include <memory>

// Containers
#include <vector>
#include <array>
#include <deque>
#include <list>
#include <forward_list>
#include <stack>
#include <queue>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>

// Algorithms & utility
#include <algorithm>
#include <numeric>
#include <functional>
#include <utility>

// File I/O
#include <fstream>

// Time
#include <chrono>
#include <ctime>

// Math & numeric limits
#include <cmath>
#include <limits>
#include <random>

// Debugging & fixed-width integers
#include <cassert>
#include <cstdint>
#include <climits>

// Optional C++17 utilities (uncomment when needed)
// #include <filesystem>
// #include <regex>
// #include <thread>
// #include <future>
// #include <mutex>

// ------- Optional helper functions -------

// Basic trim (left+right whitespace removal) - change if collision with your code
inline std::string trim_strict(const std::string &s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    if (start == s.size()) return "";
    size_t end = s.size() - 1;
    while (end > start && std::isspace(static_cast<unsigned char>(s[end]))) --end;
    return s.substr(start, end - start + 1);
}

inline std::string toUpperAlpha(const std::string &s) {
    std::string out;
    for (char c : s) {
        if (std::isalpha(static_cast<unsigned char>(c))) out.push_back(std::toupper(static_cast<unsigned char>(c)));
    }
    return out;
}

inline std::string toLowerAlpha(const std::string &s) {
    std::string out;
    for (char c : s) {
        if (std::isalpha(static_cast<unsigned char>(c))) out.push_back(std::tolower(static_cast<unsigned char>(c)));
    }
    return out;
}
