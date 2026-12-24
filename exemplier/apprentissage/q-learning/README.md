# Mise à jour Q-learning / Q-learning update

## Français

Le chariot observe deux fois le trajet C, D, G. Le premier passage coûte un
point. Le passage final rapporte 11 points, bonus de livraison inclus. Après
chaque transition, on rapproche la valeur Q de la cible. Quand l'épisode
continue, la cible ajoute à la récompense la meilleure valeur Q de l'état
suivant, pondérée par `gamma`. À la fin de l'épisode, la cible vaut la
récompense reçue.

Cette trace rejoue des actions données. Elle permet de suivre le calcul
indépendamment du choix des actions.

## English

The cart follows C, D, G twice. The first step costs one point. The last
step earns 11 points, including the delivery bonus. After each transition,
the program moves one Q value toward its target. When the episode continues,
the target adds the best Q value in the next state, scaled by `gamma`, to the
reward. When the episode ends, only the reward is used for the target.

The program replays given actions so readers can focus on the update.

## Exécution / Run

Exécutez ces commandes depuis la racine du dépôt. / Run these commands from the repository root.

```sh
make q-learning
build/c/q-learning < exemplier/apprentissage/q-learning/atelier.txt
build/cpp/q-learning < exemplier/apprentissage/q-learning/atelier.txt
build/rust/q-learning < exemplier/apprentissage/q-learning/atelier.txt
java -cp build/java QLearning < exemplier/apprentissage/q-learning/atelier.txt
python3 exemplier/apprentissage/q-learning/python/q_learning.py < exemplier/apprentissage/q-learning/atelier.txt
```

```text
C D: target=-1.000 q=-0.500
D G: target=11.000 q=5.500
C D: target=1.750 q=0.625
D G: target=11.000 q=8.250
```

## Données / Input

Dans `atelier.txt`, lire `alpha gamma`, le nombre de couples autorisés et
leurs lignes `état action`, puis le nombre de transitions et les lignes
`état action récompense état_suivant terminal`. Les étiquettes sont des
lettres de A à Z. Le dernier champ vaut 1 si l'épisode se termine après cette
action et 0 sinon. Les deux paramètres sont compris entre 0 et 1. Toutes les
valeurs Q commencent à zéro.

In `atelier.txt`, read `alpha gamma`, the number of allowed pairs and their
`state action` rows, then the number of transitions and the
`state action reward next_state terminal` rows. Labels are letters from A
to Z. The last field is 1 if the episode ends after this action and 0
otherwise. Both parameters range from 0 to 1. All Q values start at zero.
