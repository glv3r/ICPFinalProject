// TextUtil.h
// Small helpers for turning database text into numbers.
// Empty text (a NULL column) becomes 0 instead of crashing.

#pragma once
#include <string>

inline int toInt(const std::string& text) {
    return text.empty() ? 0 : std::stoi(text);
}

inline double toDouble(const std::string& text) {
    return text.empty() ? 0.0 : std::stod(text);
}
