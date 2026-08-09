#!/usr/bin/env bash

set -e

# ============================================================
# 3D Creator Installer
# ============================================================

REPO="https://github.com/0Armaan025/3d-creator"

BIN_DIR="$HOME/.local/bin"
DATA_DIR="$HOME/.local/share/3d-creator"

TMP_DIR="$(mktemp -d)"

cleanup() {
  rm -rf "$TMP_DIR"
}

trap cleanup EXIT

echo
echo "================================="
echo "        3D Creator Installer     "
echo "================================="
echo

# ============================================================
# Check dependencies
# ============================================================

if ! command -v curl >/dev/null 2>&1; then
  echo "Error: curl is required."
  exit 1
fi

if ! command -v tar >/dev/null 2>&1; then
  echo "Error: tar is required."
  exit 1
fi

# ============================================================
# Create directories
# ============================================================

echo "Creating directories..."

mkdir -p "$BIN_DIR"
mkdir -p "$DATA_DIR"

# ============================================================
# Download repository
# ============================================================

echo "Downloading 3D Creator..."

curl -fsSL \
  "$REPO/archive/refs/heads/main.tar.gz" \
  -o "$TMP_DIR/3d-creator.tar.gz"

# ============================================================
# Extract repository
# ============================================================

echo "Extracting..."

tar -xzf \
  "$TMP_DIR/3d-creator.tar.gz" \
  -C "$TMP_DIR"

REPO_DIR="$TMP_DIR/3d-creator-main"

# ============================================================
# Verify repository
# ============================================================

if [ ! -f "$REPO_DIR/3d-creator" ]; then
  echo "Error: 3d-creator executable script was not found."
  exit 1
fi

if [ ! -d "$REPO_DIR/templates/basic" ]; then
  echo "Error: basic template was not found."
  exit 1
fi

# ============================================================
# Install CLI
# ============================================================

echo "Installing 3d-creator..."

cp \
  "$REPO_DIR/3d-creator" \
  "$BIN_DIR/3d-creator"

chmod +x \
  "$BIN_DIR/3d-creator"

# ============================================================
# Install templates
# ============================================================

echo "Installing templates..."

rm -rf "$DATA_DIR/templates"

mkdir -p "$DATA_DIR/templates"

cp -r \
  "$REPO_DIR/templates" \
  "$DATA_DIR/"

# ============================================================
# Finished
# ============================================================

echo
echo "================================="
echo "      Installation complete!     "
echo "================================="
echo

echo "Installed:"
echo "  $BIN_DIR/3d-creator"

echo
echo "Try:"
echo
echo "  3d-creator my-game"
echo

# ============================================================
# PATH check
# ============================================================

case ":$PATH:" in
*":$BIN_DIR:"*) ;;
*)
  echo "Note:"
  echo "$BIN_DIR is not currently in your PATH."
  echo
  echo "Add this to your shell configuration:"
  echo
  echo "  export PATH=\"$HOME/.local/bin:$PATH\""
  echo
  ;;
esac
