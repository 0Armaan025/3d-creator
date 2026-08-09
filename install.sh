#!/usr/bin/env bash

set -e

# ============================================================
# 3D Creator Installer
# ============================================================

REPO="https://github.com/0Armaan025/3d-creator"

BIN_DIR="$HOME/.local/bin"
DATA_DIR="$HOME/.local/share/3d-creator"

echo
echo "================================="
echo "        3D Creator Installer     "
echo "================================="
echo

# ============================================================
# Check required commands
# ============================================================

if ! command -v curl >/dev/null 2>&1; then
  echo "Error: 'curl' is required."
  echo
  echo "Ubuntu/Debian:"
  echo "  sudo apt install curl"
  exit 1
fi

if ! command -v tar >/dev/null 2>&1; then
  echo "Error: 'tar' is required."
  exit 1
fi

# ============================================================
# Create directories
# ============================================================

echo "Creating directories..."

mkdir -p "$BIN_DIR"
mkdir -p "$DATA_DIR"

# ============================================================
# Download generator
# ============================================================

echo "Downloading 3D Creator..."

curl -fsSL \
  "$REPO/raw/main/3d-creator" \
  -o "$BIN_DIR/3d-creator"

chmod +x "$BIN_DIR/3d-creator"

# ============================================================
# Download templates
# ============================================================

echo "Downloading templates..."

rm -rf "$DATA_DIR/templates"

mkdir -p "$DATA_DIR/templates"

curl -fsSL \
  "$REPO/archive/refs/heads/main.tar.gz" |
  tar -xz \
    --strip-components=2 \
    -C "$DATA_DIR/templates" \
    "3d-creator-main/templates"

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
  echo '  export PATH="$HOME/.local/bin:$PATH"'
  echo
  ;;
esac
