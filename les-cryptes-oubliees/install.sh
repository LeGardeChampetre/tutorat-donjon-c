#!/bin/bash
set -e

if ! command -v apt-get >/dev/null 2>&1; then
    echo "Ce script est prevu pour Linux Mint / Debian / Ubuntu."
    exit 1
fi

if ! dpkg -s libncurses-dev >/dev/null 2>&1; then
    echo "Installation de ncurses..."
    sudo apt update
    sudo apt install -y build-essential libncurses-dev
else
    echo "ncurses est deja installe."
fi

echo "Dependances pretes. Lancez make pour compiler le jeu."
