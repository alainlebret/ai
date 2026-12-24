# Intelligence artificielle / Artificial intelligence

[![CI](https://github.com/alainlebret/ai/actions/workflows/ci.yml/badge.svg)](https://github.com/alainlebret/ai/actions/workflows/ci.yml)
[![License: Apache 2.0](https://img.shields.io/badge/license-Apache%202.0-blue.svg)](LICENSE)

## Français

Cet exemplier accompagne le cours d'intelligence artificielle à l'ENSICAEN.
Chaque exemple illustre un mécanisme du cours. Les programmes en C, C++, Rust,
Java et Python partagent les mêmes données et produisent la même trace.

| Exemple | À observer |
|---|---|
| [A* dans l'atelier](exemplier/recherche/astar/) | La priorité `g + h`, l'ordre de retrait et le chemin du chariot |
| [Mise à jour Q-learning](exemplier/apprentissage/q-learning/) | La cible et la valeur Q modifiée après chaque transition |

### Démarrage

```sh
git clone https://github.com/alainlebret/ai.git
cd ai
python3 exemplier/recherche/astar/python/astar.py < exemplier/recherche/astar/atelier.txt
```

Le résultat est le trajet `S A C D G`, de coût 4. Le guide de chaque exemple
donne les commandes pour les cinq langages et explique les données.

Exécutez `make check` pour compiler et vérifier tous les exemples. Il faut
`make`, un compilateur C11, un compilateur C++17, Rust stable, le JDK 21 et
Python 3.10 ou plus récent. La vérification s'exécute sous Linux et macOS dans
GitHub Actions. Les programmes utilisent les bibliothèques standard.

## English

These examples accompany the artificial intelligence course at ENSICAEN. Each
example shows one idea from the course. The C, C++, Rust, Java, and Python
programs read the same data and produce the same trace.

| Example | What to look for |
|---|---|
| [A* on the workshop map](exemplier/recherche/astar/) | The `g + h` priority, expansion order, and cart path |
| [Q-learning update](exemplier/apprentissage/q-learning/) | The target and updated Q value after each transition |

### Quick start

```sh
git clone https://github.com/alainlebret/ai.git
cd ai
python3 exemplier/recherche/astar/python/astar.py < exemplier/recherche/astar/atelier.txt
```

The program finds `S A C D G` with a cost of 4. Each example guide explains its
input and gives commands for all five languages.

Run `make check` to build and check all examples. You need `make`, a C11
compiler, a C++17 compiler, stable Rust, JDK 21, and Python 3.10 or later.
GitHub Actions runs the checks on Linux and macOS. The programs use the
standard libraries.

## Licence, citation et contributions / License, citation, and contributions

[Apache 2.0](LICENSE) | [CITATION.cff](CITATION.cff) | [CONTRIBUTING.md](CONTRIBUTING.md)
