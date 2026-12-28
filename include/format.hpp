#pragma once

#include <cstdint>
#include <string>
#include <unordered_set>

std::string to_lower(std::string s);
std::string normalize_ext(std::string ext);
std::unordered_set<std::string> parse_extensions(const std::string& raw);
std::string format_size(std::uintmax_t bytes);
