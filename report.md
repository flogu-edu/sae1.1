## Intro 

Le but de cette SAE est de créer une bibliothèque de jeu en C++. 

## Compilation

Les instructions de compilations et d'executions sont dans le README du projet.

Nous avons fait le choix d'utiliser CMAKE pour faciliter la compilation du projet. Cela permet de compiler tous les fichiers du projet avec une commande réduite. Cela permet aussi de choisir une version de C++ commune pour tous les utilisateurs du projet.

## Programmes 
### Menu
Le programme utilise un tableau de string pour afficher tous les jeux. Ce tableau est utilisé uniquement par l'affichage. Le lancement des jeux se fait via un switch case suivant les inputs de l'utilisateur.

### Wordle
Le jeu repose sur deux tableaux, un tableau de string pour stocker les inputs de l'utilisateur et un tableau d'int pour stocker le status des lettres (à la bonne place, existante ou inexistante).

Une première fonction permet d'initialiser le jeu (clearWordle). Elle permet de mettre toutes les lettres du tableau de string à "-" et tous les status à inexistant. 

Un mot est choisi aléatoirement parmi un tableau de string (de 5 lettres).

Une fois le jeu lancé :
- Le programme récupère l'input de l'utilisateur, verifie si l'input est valide.
- Il vérifie si la lettre est valide, présente ou invalide avec `checkWord`. La fonction utilise deux boucles `for` qui modifient le tableau contenant le status des lettres.
- L'ecran est effacé avec `clearScreen`
- Le jeu est a nouveau réaffiché avec `displayWordle` qui parcours les deux tableaux et affiche les lettres de la bonne couleur en utilisant les séquences ANSI
- Il revérifie si le joueur a gagné a perdu

Si la boucle prend fin, on affiche si le joueur a gagné ou perdu.

### Pendu
Le jeu utilise une chaine de caractères pour stocker le mot à trouver, une autre chaine de caractères pour stocker le mot de l'utilisateur, une chaine de caractères pour stocker les tentatives de l'utilisateur.

Lors de l'initialisation du jeu, un mot aléatoire est choisi dans un tableau de string avec `getRandomWord`, les tentatives et le mot de l'utilisateur sont vidés. `init` permet de mettre autant de '_' dans le mot de l'utilisateur que le nombre de lettres dans le mot choisi aléatoirement.

Une fois le jeu lancé, tant que l'utilisateur n'a pas gagné et qu'il n'a pas atteint le nombre d'essais :
- On récupère l'input de l'utilisateur (mis en majuscule)
- On parcours la chaine de caractères du mot a deviner pour vérifier si la lettre choisie est présente dans le mot. Si la lettre n'est pas présente, on l'ajoute aux essais.
- On efface l'écran et on affiche le pendu. Pour afficher le dessin du pendu, on utilise `R"()"` pour facilement écrire un ASCII art.

### Pow_n (puissance n)

Pow_n est un simple jeu de puissance 4. Au lancement, le joueur choisit le nombre de colonnes `c`. La grille fait alors `c - 2` lignes et il faut aligner `c - 2` pions pour gagner.

#### Fonctionnement
- **Grille** : un `vector<vector<char>>` (pour avoir une grille) rempli de `'.'` (case vide), `'X'` ou `'O'`. `displayPow_n` l'affiche avec les numéros de colonnes en dessous.
- **Saisie** : `askInt` lit la réponse en `string` et ne l'accepte que si elle correspond à un nombre entre 1 et le nombre de colonnes. Une saisie invalide ne fait donc pas planter le programme.
- **Gravité** : le pion part de la ligne du bas et remonte jusqu'à la première case vide. Si la colonne est pleine, un message s'affiche et le joueur rejoue.
- **Victoire** : on ne parcourt pas toute la grille. `checkVictory` regarde seulement autour du dernier pion posé, dans 4 directions (horizontale, verticale, deux diagonales). Pour chacune, `countPawns` compte les pions identiques d'un côté puis de l'autre ; si `1 + gauche + droite >= n`, le joueur gagne.
- **Égalité** : un compteur de tours s'arrête quand toutes les cases (`lignes × colonnes`) sont remplies.

#### Limites
Le nombre de colonnes est lu directement avec `cin >> columns`, sans vérification : une valeur trop petite (moins de 3) ou du texte donne une grille invalide.

### Blackjack

Le joueur affronte le croupier (dealer). Le but est d'avoir une main plus proche de 21 que celle du croupier, sans dépasser 21.

#### Fonctionnement
- **Cartes** : une `struct Cards` contient le rang (1 à 13), la valeur (As = 11, figures = 10, sinon la valeur simple) et la couleur (`H`, `D`, `C`, `S`). `createCards` génère les 52 cartes du jeu.
- **Valeur d'une main** : `handValue` additionne les cartes en comptant les As à 11, puis retire 10 pour chaque As tant que la main dépasse 21. Un As vaut donc 11 ou 1 selon ce qui arrange le joueur.
- **Début de partie** : deux cartes pour le joueur et deux pour le croupier, dont une seule est visible. Un Blackjack (21 avec deux cartes) termine la manche directement (`isBlackjack`), et si les deux en ont un, c'est une égalité.
- **Tour du joueur** : `playerTurn` lui demande de tirer (`1`) ou de rester (`0`) tant qu'il ne dépasse pas 21. S'il dépasse, il perd (« bust »).
- **Tour du croupier** : `dealerTurn` suit la règle classique du casino : il tire tant qu'il a moins de 17.
- **Résultat** : le croupier perd s'il dépasse 21, sinon on compare les deux mains.
- **Rejouer** : `blackjack()` lance une manche dans une boucle `do ... while (askReplay())`, puis revient au menu.

#### Limites
Les cartes sont tirées au hasard avec `deck[rand() % 52]` sans être retirées du paquet, donc la même carte peut sortir plusieurs fois dans une manche.