#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <unordered_set>
#include <vector>

struct FileEntry {
    std::filesystem::path path;
    std::uintmax_t size;
};

struct ScanOptions {
    std::filesystem::path target;
    std::uintmax_t min_bytes = 0;
    std::unordered_set<std::string> target_exts;
    bool only_no_ext = false;
};

struct ScanResult {
    std::vector<FileEntry> entries;
    std::uintmax_t total_bytes = 0;
};

ScanResult scan_files(const ScanOptions& opts);
std::vector<std::filesystem::path> find_broken_links(const std::filesystem::path& target);
