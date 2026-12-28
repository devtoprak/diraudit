# diraudit

A modular, open-source C++17 command-line file system auditing tool for Linux, built with CMake.

## Features

- **Recursive Directory Scanning:** Traverses directories using `std::filesystem` while skipping permission errors cleanly.
- **Size Filtering (`--min-mb`):** Filters files above a given size threshold in megabytes.
- **Top Results (`--top <n>`):** Sorts matching entries from largest to smallest and limits output to `n` items.
- **Extension Filtering (`--ext` & `--no-ext`):** Filters by comma-separated extensions (case-insensitive) or finds files without an extension.
- **Broken Symlink Detection (`--broken-links`):** Finds symbolic links pointing to non-existent targets.
- **Summary Report (`--summary`):** Prints total matching file count and aggregate size.

## Project Structure

```text
diraudit/
├── CMakeLists.txt
├── install.sh
├── include/
│   ├── format.hpp
│   └── scanner.hpp
└── src/
    ├── main.cpp
    ├── format.cpp
    └── scanner.cpp
```

## Quick Install (Linux)

Clones the repository, builds from source with CMake, and installs `diraudit` into `~/.local/bin`:

```bash
curl -fsSL \
  https://raw.githubusercontent.com/devtoprak/diraudit/main/install.sh \
  | bash
```

If `~/.local/bin` is not in your `PATH`, add this to your `~/.bashrc` or `~/.zshrc`:

```bash
export PATH="$HOME/.local/bin:$PATH"
```

## Build from Source

Requirements:
- Linux
- A C++17-capable compiler (`g++` or `clang++`)
- CMake (`3.16+`)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Usage

```text
Usage: diraudit <directory_path> [options]

Options:
  --min-mb <size>        Minimum file size in MB
  --top <n>              Show top N largest matches
  --ext <e1,e2,...>      Filter by comma-separated extensions
  --no-ext               Match only files without an extension
  --broken-links         Find broken symbolic links
  --summary              Print summary statistics
```

### Examples

```bash
# Scan a directory and show a summary
diraudit /var/log --summary

# Show the 5 largest files over 10 MB
diraudit ~ --min-mb 10 --top 5 --summary

# Filter specific extensions (case-insensitive)
diraudit /path/to/dir --ext log,txt,md --summary

# Find files without an extension
diraudit /path/to/dir --no-ext

# Find broken symbolic links
diraudit /path/to/dir --broken-links --summary
```

## Roadmap

- `--max-depth <n>` option to limit directory traversal depth
- Additional output formats and filtering options

## License

This project is licensed under the GNU General Public License v3.0 (GPL-3.0). See the `LICENSE` file for details.
