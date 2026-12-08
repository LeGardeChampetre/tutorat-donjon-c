#!/bin/bash

set -e

echo "Installation des dépendances du jeu..."

sudo apt update
sudo apt install -y build-essential libncurses-dev

echo "Installation terminée !"
