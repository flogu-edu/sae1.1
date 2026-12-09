# Programme « tictacstack »

## Ce que fait le programme

C'est un morpion à pions empilables (Tic Tac Stack) à deux joueurs, sur le terminal.

- Croix (X) contre Cercles (O), sur une grille de N × N cases ;
- les tailles de la grille (N) et de chaque case sont choisies au lancement ;
- chaque pion a une taille : de 1 jusqu'à `(tailleCase + 1) / 2` ;
- les pions sont dessinés en caractères et centrés dans leur case : la croix est faite de deux diagonales de `X`, le cercle est un contour carré de `O` (un seul `O` pour la taille 1) ;
- règle de pose : dans une case, un pion de taille t ne peut être posé que si le pion actuellement au sommet est de taille t − 1. On empile donc dans l'ordre 1, 2, 3… (par l'un ou l'autre des joueurs). Sur une case vide, seule la taille 1 est possible ;
- victoire : un joueur gagne quand, sur N cases alignées (ligne, colonne ou une des deux diagonales), son pion est au sommet, c'est-à-dire strictement plus grand que celui de l'adversaire dans la case ;
- match nul : quand tous les pions possibles ont été posés sans vainqueur (nombre de coups = N² × nombre de tailles de pion).

### Exemples de tailles

| Taille d'une case | Tailles de pion possibles | Place prise par le plus gros pion |
|---|---|---|
| 3 | 1, 2 | 3 × 3 |
| 4 | 1, 2 | 3 × 3 |
| 5 | 1, 2, 3 | 5 × 5 |

Contraintes de saisie : la grille doit faire au moins 3 × 3, la taille de case doit être ≥ 1, et l'affichage complet (`N × tailleCase + (N − 1)` caractères de côté) doit tenir dans 100 × 100, sinon le programme redemande les deux valeurs.

## Déroulement d'une partie

fonction `Partie` (`4Partie.h`) :

1. `initGrille` demande la taille de la grille puis la taille de chaque case.
2. `debutPartie` initialise le plateau d'affichage (`creerGrille`) puis demande « Qui commence ? » (`croix` ou `cercle`, en minuscules ou majuscules).
3. Le plateau vide est affiché, le nombre total de coups possibles est calculé, et les tableaux logiques des deux joueurs sont initialisés à `"0"`.
4. Boucle tant qu'il n'y a ni victoire des croix, ni victoire des cercles, ni plateau complet :
   1. le joueur courant saisit une taille de pion (`initPion`) puis une colonne et une ligne (`initPos`) ;
   2. `jouerPossible` vérifie la règle « taille au sommet + 1 » ; sinon « Coup impossible ! » et on redemande ;
   3. `jouerPion` dessine le pion, met à jour le tableau logique et réaffiche le plateau ;
   4. le compteur de coups est incrementé, et c'est à l'autre joueur.
5. À la fin, le programme affiche "les croix ont gagnées", "les ronds ont gagnées" ou "Match nul !".

### Les quatre tableaux

Ce sont tous des `std::string [100][100]` créés dans `tictacstack()` :

| Tableau | Rôle | Indices |
|---|---|---|
| `partie` | affichage : les caractères `* - \| + X O` | à partir de 0 |
| `tabX` | logique des croix : ce que chaque case contient pour les croix | à partir de 1 (ligne/colonne du joueur) |
| `tabO` | logique des cercles | à partir de 1 |

Dans les tableaux logiques, une case jamais jouée vaut `"0"` ; une case jouée vaut `"X3"` (croix de taille 3) ou `"O2"` (cercle de taille 2).

## Qui inclut quoi (fichiers réellement utilisés)

```
tictacstack.cpp
└── 4Partie.h
    ├── 2initGrille.h  (via 3debutPartie.h)
    ├── 3debutPartie.h → 1creerGrille.h, initPion.h, initPos.h, 2initGrille.h
    ├── 2afficherGrille.h
    ├── jouerPossible.h → tailleDansCase.h
    ├── jouerPion.h → 2afficherGrille.h, TabPosCroix.h, TabPosCercle.h
    ├── 5victoireX.h / 5victoireO.h → estAuSommet.h → tailleDansCase.h
    └── initTabPosCroix.h / initTabPosCercle.h
```

Structures : `structGrille.h` et `structpos.h` sont incluses un peu partout.

---

## Fichier par fichier

### Fichiers de départ

#### `tictacstack.h`
Contient la déclaration `void tictacstack();` avec son `#ifndef`.

#### `tictacstack.cpp`
Définit `tictacstack()` : crée la structure `grille taille` et les quatre tableaux (`tab`, `partie`, `tabX`, `tabO`), puis appelle `Partie(taille, partie, tabX, tabO)`.


### Préparation de la partie

#### `2initGrille.h`
`grille initGrille(grille & taille)` : demande « Taille de la grille ? » (refuse ≤ 2) et « Taille de chaque case ? » (refuse ≤ 0). Si le plateau complet dépasse 100 caractères de côté, recommence les deux questions. Une saisie non numérique est refusée (« Impossible ! ») : le flux est remis en état avec `cin.clear()` puis la ligne est vidée avec `cin.ignore`. Renvoie la structure remplie.

#### `3debutPartie.h`
`std::string debutPartie(grille & taille, std::string tab[][100])` : construit le plateau d'affichage avec `creerGrille`, puis demande « Qui commence ? » en boucle jusqu'à obtenir `croix` ou `cercle` (la saisie est passée en minuscules). Renvoie ce texte.

#### `1creerGrille.h`
`void creerGrille(grille taille, std::string tab[][100])` : remplit le tableau d'affichage. Taille totale = `N × tailleCase + (N − 1)`. Pour chaque caractère :
- ligne de séparation et pas colonne de séparation → `-` ;
- colonne de séparation et pas ligne → `|` ;
- les deux → `+` ;
- sinon (intérieur d'une case) → `*`.

#### `2afficherGrille.h`
`void afficherGrille(grille taille, std::string tab[][100])` : affiche le tableau.

#### `initTabPosCroix.h` et `initTabPosCercle.h`
Deux fonctions identiques (`grille taille, std::string tab[][100]`) : mettent `"0"` dans toutes les cases logiques de 1 à N. Une pour `tabX`, une pour `tabO`.

### Saisies

#### `initPion.h`
`int initPion(int tailleCase)` : demande « Taille du pion ? » et redemande tant que la valeur n'est pas entre 1 et `(tailleCase + 1) / 2`.

#### `initPos.h`
`position initPos(int tailleGrille)` : demande « Quelle colonne ? » puis « Quelle ligne ? », chacune entre 1 et N. Renvoie une `position`.

### Règles

#### `tailleDansCase.h`
`int tailleDansCase(const std::string & contenu)` : lit la taille du pion dans une case logique. Chaîne de moins de 2 caractères (`"0"`) → 0. Sinon on ignore la première lettre (`X` ou `O`) et on convertit le reste avec `std::stoi` (`"X3"` → 3).

#### `jouerPossible.h`
`bool jouerPossible(position pos, int taillePion, tabX, tabO)` : récupère la taille présente chez les croix et chez les cercles dans la case, prend la plus grande, et renvoie `true` si `taillePion == taillePresente + 1`.

#### `estAuSommet.h`
`bool estAuSommet(tabJoueur, tabAdverse, ligne, colonne)` : `true` si la taille du joueur dans la case est strictement supérieure à celle de l'adversaire.

#### `5victoireX.h` et `5victoireO.h`
`bool victoireX(tabX, tabO, taille)` et `bool victoireO(tabX, tabO, taille)` : même algorithme, avec les rôles des deux joueurs inversés. Elles testent dans l'ordre :
1. chaque ligne : N cases au sommet ?
2. chaque colonne ;
3. la diagonale (1,1) → (N,N) ;
4. l'anti-diagonale (N,1) → (1,N).

Un compteur est incrémenté à chaque case où `estAuSommet` est vrai ; s'il atteint N, la fonction renvoie `true`.

### Jeu d'un coup

#### `jouerPion.h`
`void jouerPion(position pos, grille taille, int taillePion, std::string joueur, std::string partie[][100], std::string tab[][100])` :
1. vérifie que la case est dans la grille et que le pion tient dans la case (`2 × taillePion − 1 ≤ tailleCase`) ;
2. calcule le centre de la case dans le tableau d'affichage : `(colonne − 1) × (tailleCase + 1) + décalage`, avec un décalage de `tailleCase / 2` pour une case impaire, ou `(tailleCase − 1) / 2` pour une case paire (pas de milieu exact, on prend le caractère juste avant) ;
3. dessine le pion : la croix avec quatre diagonales de longueur `taillePion − 1`, le cercle avec les quatre côtés d'un carré de demi-côté `taillePion − 1` (un seul `O` si la taille est 1) ;
4. met à jour le tableau logique du joueur (`TabPosCroix` ou `TabPosCercle`) ;
5. réaffiche le plateau.

#### `TabPosCroix.h` et `TabPosCercle.h`
Écrivent dans le tableau logique : `tab[ligne][colonne] = "X" + taille` (ou `"O" + taille`). Par exemple `"X2"`.

