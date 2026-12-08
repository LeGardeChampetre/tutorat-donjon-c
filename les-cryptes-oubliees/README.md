# Les Cryptes oubliées

Un mini-roguelike ASCII au tour par tour, écrit en C pour Linux et ncurses.

## Installation

Sur Linux Mint / Ubuntu / Debian :

```bash
./install.sh
```

Le script peut demander le mot de passe administrateur pour installer `libncurses-dev`.

## Compilation

```bash
make
```

Ou directement :

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c game.c ui.c -lncurses -o cryptes
```

## Lancement

```bash
./cryptes
```

## Commandes

- `Z Q S D` ou flèches : déplacement
- `I` : inventaire
- `P` : boire une potion
- `V` : sauvegarder dans `cryptes.sav`
- `Entrée` : descendre lorsque le joueur est sur l'escalier `>`
- `Échap` : quitter

Les monstres sont attaqués en tentant d'avancer sur leur case. Les monstres proches réagissent après les actions du joueur. Une porte `+` nécessite une clé : trouvez-la avant de rejoindre l'escalier.

## Symboles

`@` joueur, `M` monstre, `B` boss, `#` mur, `.` sol, `!` piège, `P` potion, `$` or, `k` clé, `+` porte verrouillée, `>` escalier, `*` artefact.

## Notes de conception

Le projet utilise C11 et sépare la logique du jeu (`game.c`) de l'interface ncurses (`ui.c`). Les monstres et les objets sont stockés dans des tableaux dynamiques. La sauvegarde est écrite dans un fichier texte.
