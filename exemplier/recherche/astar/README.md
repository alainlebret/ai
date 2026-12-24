# A* dans l'atelier / A* on the workshop map

![Plan de l'atelier vu de dessus / Top view of the workshop](../../../figures/atelier.svg)

[Graphe des passages et des coûts / Graph with passages and costs](../../../figures/atelier-couts.svg)

## Français

Le chariot va de S au quai G. Chaque passage est orienté et porte un coût.
`g` est le meilleur coût connu depuis S, `h` estime le coût restant et
`g + h` donne la priorité. Le programme extrait le noeud de plus petite
priorité, met à jour ses voisins et mémorise leurs prédécesseurs. L'arrêt a
lieu lorsque G est extrait.

L'exemple balaie un petit ensemble d'états pour garder le calcul de la
priorité lisible. Les voisins sont examinés par ordre alphabétique. À égalité,
la première découverte passe en premier.

## English

The cart goes from S to dock G. Each directed passage has a cost. `g` is the
best cost known from S, `h` estimates the remaining cost, and `g + h` is the
priority. The program expands the node with the lowest priority, updates its
neighbors, and keeps their parents. It stops when it selects G.

The example scans a small set of nodes to keep the priority calculation easy
to follow. It examines neighbors in alphabetical order and breaks ties by
discovery order.

## Exécution / Run

Exécutez ces commandes depuis la racine du dépôt. / Run these commands from the repository root.

```sh
make astar
build/c/astar < exemplier/recherche/astar/atelier.txt
build/cpp/astar < exemplier/recherche/astar/atelier.txt
build/rust/astar < exemplier/recherche/astar/atelier.txt
java -cp build/java AStar < exemplier/recherche/astar/atelier.txt
python3 exemplier/recherche/astar/python/astar.py < exemplier/recherche/astar/atelier.txt
```

```text
Expanded: S A C D G
Path: S A C D G
Cost: 4
```

## Données / Input

Dans `atelier.txt`, lire le départ et le but, le nombre de lieux, les lignes
`lieu h`, puis le nombre de passages et les lignes `source destination coût`.
Les étiquettes sont des lettres de A à Z. Les coûts sont des entiers
strictement positifs. Les valeurs de `h` sont des entiers positifs ou nuls,
avec `h(but) = 0` et `h(source) <= coût + h(destination)` pour chaque passage.
Les coûts et estimations sont bornés à 1 000 000.

In `atelier.txt`, read the start and goal, the number of nodes, the
`node h` rows, the number of passages, and the `from to cost` rows. Labels
are letters from A to Z. Costs are positive integers. Heuristic estimates
are nonnegative integers with `h(goal) = 0` and
`h(from) <= cost + h(to)` on each passage. Costs and estimates are at most
1,000,000.
