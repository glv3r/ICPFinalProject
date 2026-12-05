// TextUtil.h
// Small helpers for converting between text and numbers.

#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>

// Database text -> number. Empty text (a NULL column) becomes 0 instead of crashing.
inline int toInt(const std::string& text) {
    return text.empty() ? 0 : std::stoi(text);
}

inline double toDouble(const std::string& text) {
    return text.empty() ? 0.0 : std::stod(text);
}

// Number -> text with a fixed number of decimals: formatNumber(3.4375, 2) -> "3.44"
inline std::string formatNumber(double value, int decimals) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(decimals) << value;
    return out.str();
}

// "CS 112,MATH 211" -> { "CS 112", "MATH 211" }   ("" -> empty list)
inline std::vector<std::string> splitCsv(const std::string& text) {
    std::vector<std::string> parts;
    std::stringstream stream(text);
    std::string part;
    while (std::getline(stream, part, ',')) {
        if (!part.empty()) parts.push_back(part);
    }
    return parts;
}