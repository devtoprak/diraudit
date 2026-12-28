#include "format.hpp"
#include "scanner.hpp"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <string>
#include <system_error>

namespace fs = std::filesystem;

void print_usage() {
    std::cout << "Usage: diraudit <directory_path> [--min-mb <size>] [--top <n>] "
                 "[--ext <ext1,ext2,...>] [--no-ext] [--broken-links] [--summary]\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }

    ScanOptions opts;
    opts.target = argv[1];

    std::size_t top_n = 0; // 0 = all matches
    bool find_broken = false;
    bool show_summary = false;

    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--min-mb" && i + 1 < argc) {
            try {
                unsigned long long mb = std::stoull(argv[++i]);
                opts.min_bytes = static_cast<std::uintmax_t>(mb) * 1024ULL * 1024ULL;
            } catch (const std::exception&) {
                std::cerr << "Error: Invalid number for --min-mb\n";
                return 1;
            }
        } else if (arg == "--top" && i + 1 < argc) {
            try {
                top_n = static_cast<std::size_t>(std::stoull(argv[++i]));
            } catch (const std::exception&) {
                std::cerr << "Error: Invalid number for --top\n";
                return 1;
            }
        } else if (arg == "--ext" && i + 1 < argc) {
            opts.target_exts = parse_extensions(argv[++i]);
        } else if (arg == "--no-ext") {
            opts.only_no_ext = true;
        } else if (arg == "--broken-links") {
            find_broken = true;
        } else if (arg == "--summary") {
            show_summary = true;
        } else if (arg == "--help" || arg == "-h") {
            print_usage();
            return 0;
        } else {
            std::cerr << "Error: Unknown or incomplete option -> " << arg << "\n";
            print_usage();
            return 1;
        }
    }

    std::error_code ec;
    if (!fs::exists(opts.target, ec) || !fs::is_directory(opts.target, ec)) {
        std::cerr << "Error: Valid directory not found -> " << opts.target << "\n";
        return 1;
    }

    if (find_broken) {
        auto broken_links = find_broken_links(opts.target);
        std::size_t limit = (top_n > 0 && top_n < broken_links.size()) ? top_n : broken_links.size();

        for (std::size_t i = 0; i < limit; ++i) {
            std::cout << "[BROKEN]\t" << broken_links[i].string() << "\n";
        }

        if (show_summary) {
            std::cout << "\nSummary: " << broken_links.size() << " broken symlink(s) found";
            if (limit < broken_links.size()) {
                std::cout << " (showing top " << limit << ")";
            }
            std::cout << "\n";
        }
        return 0;
    }

    ScanResult result = scan_files(opts);
    std::size_t limit = (top_n > 0 && top_n < result.entries.size()) ? top_n : result.entries.size();

    for (std::size_t i = 0; i < limit; ++i) {
        std::cout << std::setw(10) << format_size(result.entries[i].size)
                  << "\t" << result.entries[i].path.string() << "\n";
    }

    if (show_summary) {
        std::cout << "\nSummary: " << result.entries.size() << " file(s), total size: "
                  << format_size(result.total_bytes);
        if (limit < result.entries.size()) {
            std::cout << " (showing top " << limit << ")";
        }
        std::cout << "\n";
    }

    return 0;
}
