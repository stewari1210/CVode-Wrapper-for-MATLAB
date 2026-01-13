#!/bin/bash
# macOS Quick Setup Script for CVODE Wrapper
# This script checks prerequisites and guides you through setup

echo "================================================"
echo "CVODE Wrapper for MATLAB - macOS Setup Checker"
echo "================================================"
echo ""

# Check if running on macOS
if [[ "$OSTYPE" != "darwin"* ]]; then
    echo "❌ Error: This script is for macOS only"
    exit 1
fi
echo "✓ Running on macOS"

# Check for Xcode Command Line Tools
echo ""
echo "Checking for Xcode Command Line Tools..."
if xcode-select -p &> /dev/null; then
    echo "✓ Xcode Command Line Tools installed at: $(xcode-select -p)"
else
    echo "❌ Xcode Command Line Tools not found"
    echo ""
    echo "To install, run:"
    echo "  xcode-select --install"
    echo ""
    echo "After installation, run this script again."
    exit 1
fi

# Check for gcc/clang
echo ""
echo "Checking for C compiler..."
if command -v gcc &> /dev/null; then
    echo "✓ GCC/Clang found: $(gcc --version | head -n 1)"
else
    echo "❌ No C compiler found"
    exit 1
fi

# Check for MATLAB
echo ""
echo "Checking for MATLAB..."
if command -v matlab &> /dev/null; then
    echo "✓ MATLAB found in PATH"
    matlab -batch "disp(['MATLAB Version: ' version]); exit" 2>/dev/null
else
    echo "⚠️  MATLAB not found in PATH"
    echo "   You may need to run MATLAB from the GUI"
    echo "   or add MATLAB to your PATH"
fi

# Check for ar and ranlib
echo ""
echo "Checking for archive tools..."
if command -v ar &> /dev/null && command -v ranlib &> /dev/null; then
    echo "✓ ar and ranlib found"
else
    echo "❌ Archive tools not found"
    exit 1
fi

# Detect architecture
echo ""
echo "Checking system architecture..."
ARCH=$(uname -m)
echo "✓ Architecture: $ARCH"
if [[ "$ARCH" == "arm64" ]]; then
    echo "  (Apple Silicon detected)"
elif [[ "$ARCH" == "x86_64" ]]; then
    echo "  (Intel Mac detected)"
fi

echo ""
echo "================================================"
echo "✓ All prerequisites met!"
echo "================================================"
echo ""
echo "Next steps:"
echo "1. Open MATLAB"
echo "2. Navigate to this directory"
echo "3. Run: cd CVode"
echo "4. Run: setupCVode"
echo "5. Run: cd .."
echo "6. Try the examples in the Examples/ folder"
echo ""
echo "For detailed instructions, see MACOS_SETUP.md"
echo ""
