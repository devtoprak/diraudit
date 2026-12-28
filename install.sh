#!/usr/bin/env bash
set -euo pipefail

REPO_URL="${DIRAUDIT_REPO_URL:-https://github.com/devtoprak/diraudit.git}"
REF="${DIRAUDIT_REF:-main}"
INSTALL_DIR="${HOME}/.local/bin"
PATH_LINE='export PATH="$HOME/.local/bin:$PATH"'

require_cmd() {
    if ! command -v "$1" >/dev/null 2>&1; then
        echo "Error: '$1' was not found. Please install it first." >&2
        exit 1
    fi
}

require_cmd git
require_cmd cmake
require_cmd c++

TMP_DIR="$(mktemp -d)"
cleanup() {
    rm -rf "$TMP_DIR"
}
trap cleanup EXIT

echo "Cloning diraudit (${REF})..."
git clone --depth 1 --branch "$REF" "$REPO_URL" "$TMP_DIR/diraudit"

echo "Building diraudit from source..."
cmake -S "$TMP_DIR/diraudit" -B "$TMP_DIR/diraudit/build" -DCMAKE_BUILD_TYPE=Release
cmake --build "$TMP_DIR/diraudit/build" -j

mkdir -p "$INSTALL_DIR"
install -m 0755 "$TMP_DIR/diraudit/build/diraudit" "$INSTALL_DIR/diraudit"

add_to_rc_if_missing() {
    local rc_file="$1"
    mkdir -p "$(dirname "$rc_file")"
    touch "$rc_file"
    if ! grep -Fqx "$PATH_LINE" "$rc_file"; then
        {
            echo ""
            echo "# Added by diraudit installer"
            echo "$PATH_LINE"
        } >> "$rc_file"
        echo "Added $INSTALL_DIR to $rc_file"
    fi
}

add_to_rc_if_missing "$HOME/.bashrc"
add_to_rc_if_missing "$HOME/.zshrc"

echo "Installed diraudit to $INSTALL_DIR/diraudit"
echo "Run 'source ~/.zshrc' or 'source ~/.bashrc' (or open a new terminal) to use 'diraudit'."

