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

Un mot est choisi aléatoirement parmi un tableau de string 