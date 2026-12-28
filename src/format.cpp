#include "format.hpp"

#include <cctype>
#include <iomanip>
#include <sstream>

std::string to_lower(std::string s) {
    for (char& ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return s;
}

std::string normalize_ext(std::string ext) {
    ext = to_lower(ext);
    if (!ext.empty() && ext.front() != '.') {
        ext = "." + ext;
    }
    return ext;
}

std::unordered_set<std::string> parse_extensions(const std::string& raw) {
    std::unordered_set<std::string> result;
    std::stringstream ss(raw);
    std::string item;

    while (std::getline(ss, item, ',')) {
        std::string norm = normalize_ext(item);
        if (!norm.empty()) {
            result.insert(norm);
        }
    }
    return result;
}

std::string format_size(std::uintmax_t bytes) {
    const char* units[] = {"B", "KB", "MB", "GB", "TB"};
    double size = static_cast<double>(bytes);
    int unit_idx = 0;

    while (size >= 1024.0 && unit_idx < 4) {
        size /= 1024.0;
        ++unit_idx;
    }

    std::ostringstream oss;
    if (unit_idx == 0) {
        oss << bytes << " B";
    } else {
        oss << std::fixed << std::setprecision(2) << size << " " << units[unit_idx];
    }
    return oss.str();
}
