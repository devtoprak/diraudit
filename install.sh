#!/usr/bin/env bash
set -euo pipefail

REPO_URL="${DIRAUDIT_REPO_URL:-https://github.com/devtoprak/diraudit.git}"
REF="${DIRAUDIT_REF:-main}"
INSTALL_DIR="${HOME}/.local/bin"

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
git clone --depth 1 --branch "$REF" "$REPO_URL" "$TMP_DIR/diraudit" >/dev/null 2>&1

echo "Building diraudit from source..."
cmake -S "$TMP_DIR/diraudit" -B "$TMP_DIR/diraudit/build" -DCMAKE_BUILD_TYPE=Release >/dev/null
cmake --build "$TMP_DIR/diraudit/build" -j

mkdir -p "$INSTALL_DIR"
install -m 0755 "$TMP_DIR/diraudit/build/diraudit" "$INSTALL_DIR/diraudit"

echo "Installed diraudit to $INSTALL_DIR/diraudit"

case ":$PATH:" in
    *":$INSTALL_DIR:"*) ;;
    *)
        echo ""
        echo "Warning: $INSTALL_DIR is not currently in your PATH."
        echo "Add this line to your ~/.bashrc or ~/.zshrc and restart your shell:"
        echo "  export PATH=\"\$HOME/.local/bin:\$PATH\""
        ;;
esac
