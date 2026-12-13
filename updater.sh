#!/bin/bash
set -e
if ! REL=$(curl -fsSL https://raw.githubusercontent.com/MidnightPavlaka635920/Minecraft-ModM/refs/heads/main/ver.txt);then
    echo "Version get failed"
    exit 3
fi
echo "Updating..."
git pull origin main
git switch --detach "v${REL}"
if ! make "-j$(nproc)";then
    echo "compilation failed"
    exit 72
fi
sudo make install
git switch -
