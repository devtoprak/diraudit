#include "scanner.hpp"
#include "format.hpp"

#include <algorithm>
#include <system_error>

namespace fs = std::filesystem;

ScanResult scan_files(const ScanOptions& opts) {
    ScanResult result;
    std::error_code ec;

    for (const auto& entry : fs::recursive_directory_iterator(
             opts.target, fs::directory_options::skip_permission_denied, ec)) {
        if (ec) {
            ec.clear();
            continue;
        }

        if (entry.is_regular_file(ec) && !ec) {
            std::string file_ext = to_lower(entry.path().extension().string());

            if (opts.only_no_ext) {
                bool matches_no_ext = file_ext.empty();
                bool matches_ext_list =
                    !opts.target_exts.empty() && (opts.target_exts.find(file_ext) != opts.target_exts.end());
                if (!matches_no_ext && !matches_ext_list) {
                    continue;
                }
            } else if (!opts.target_exts.empty()) {
                if (opts.target_exts.find(file_ext) == opts.target_exts.end()) {
                    continue;
                }
            }

            auto sz = entry.file_size(ec);
            if (!ec && sz >= opts.min_bytes) {
                result.entries.push_back({entry.path(), sz});
                result.total_bytes += sz;
            }
        }
    }

    std::sort(result.entries.begin(), result.entries.end(),
              [](const FileEntry& a, const FileEntry& b) { return a.size > b.size; });

    return result;
}

std::vector<fs::path> find_broken_links(const fs::path& target) {
    std::vector<fs::path> broken_links;
    std::error_code ec;

    for (const auto& entry : fs::recursive_directory_iterator(
             target, fs::directory_options::skip_permission_denied, ec)) {
        if (ec) {
            ec.clear();
            continue;
        }

        std::error_code sym_ec;
        fs::file_status sym_status = entry.symlink_status(sym_ec);
        if (!sym_ec && fs::is_symlink(sym_status)) {
            std::error_code target_ec;
            if (!fs::exists(entry.path(), target_ec)) {
                broken_links.push_back(entry.path());
            }
        }
    }

    return broken_links;
}
