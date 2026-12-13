#!/bin/bash
set -e
REL=3.1.1
echo "Updating..."
git pull origin main
git switch --detach "v${REL}"
if ! make "-j$(nproc)";then
    echo "compilation failed"
    exit 72
fi
sudo make install
git switch -
