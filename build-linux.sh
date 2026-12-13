
#!/usr/bin/env bash
set -euo pipefail
set -e
RELEASE=3.1.1
if [[ ! -f /etc/os-release ]]; then
    echo "Cannot identify this Linux distribution."
    exit 1
fi

source /etc/os-release

echo "Detected: ${PRETTY_NAME:-$ID}"

case "$ID" in
    ubuntu|debian|pop)
        PM=apt
        PACKAGES=(
            build-essential cmake pkg-config
            libcurl4-openssl-dev nlohmann-json3-dev libssl-dev
        )
        ;;
    arch|endeavouros|manjaro)
        PM=pacman
        PACKAGES=(
            base-devel cmake pkgconf
            curl nlohmann-json openssl
        )
        ;;
    fedora)
        PM=dnf
        PACKAGES=(
            gcc-c++ make cmake pkgconf-pkg-config
            libcurl-devel nlohmann-json-devel openssl-devel
        )
        ;;
    opensuse*|sles)
        PM=zypper
        PACKAGES=(
            gcc-c++ make cmake pkg-config
            libcurl-devel nlohmann_json-devel libopenssl-devel
        )
        ;;
    *)
        echo "Unsupported distribution: $ID"
        echo "Add its package names to this script's case statement."
        exit 1
        ;;
esac

echo "Packages to install: ${PACKAGES[*]}"
read -r -p "Install these packages? [y/N] " answer

if [[ "$answer" =~ ^[Yy]$ ]]; then
    case "$PM" in
        apt)
            sudo apt update
            sudo apt install -y "${PACKAGES[@]}"
            ;;
        pacman)
            sudo pacman -S --needed --noconfirm "${PACKAGES[@]}"
            ;;
        dnf)
            sudo dnf install -y "${PACKAGES[@]}"
            ;;
        zypper)
            sudo zypper install -y "${PACKAGES[@]}"
            ;;
    esac
else
    echo "Skipping package installation."
fi

echo
echo "Downloading source..."
if git clone --branch "v${RELEASE}" "https://github.com/MidnightPavlaka635920/Minecraft-ModM.git";then
    cd Minecraft-ModM
else
    echo "Failed to retreive repo."
    exit 3
fi
echo
echo "Starting build..."

if ! make -j"$(nproc)"; then
    echo "Compilation failed."
    exit 1
fi

echo
echo "Installing package..."

if ! sudo make install; then
    echo "Installation failed."
    exit 1
fi

echo "Build and install finished."
echo "Build and install finished."

