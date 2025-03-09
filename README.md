# Structures autoréférentes: files d'entiers

On se propose d'implementer des files d'entiers, structures de données
de type FIFO (*first in, first out*) dans laquelle les premiers éléments ajoutés sont les premiers
éléments à être enlevés (vous avez étudié cela en ASD).

Notre implémentation se base sur une liste chaînée de nœuds.
Chaque nœud contient une valeur entière. De plus :

* le premier nœud de la file pointe sur le second,
* le second pointe sur le 3e
* etc.

Une file est elle-même une structure qui mémorise principalement une
référence vers le 1er nœud.
Afin de permettre d'enfiler une nouvelle valeur en fin de file sans
avoir à parcourir la liste chainée, la structure mémorise également
une référence vers le dernier nœud.

L'objectif principal de ce TP est de code le fichier [ififo.c](ififo.c).
Les fonctions attendues sont décrites dans le fichier d'entête [ififo.h](ififo.h).

Vous n'êtes à priori pas censé modifier autre chose que le fichier [ififo.c](ififo.c) en terme de code C.

1. Avant toute chose, écrivez un makefile qui permet de compiler de manière séparée le programme [test_ififo.c](test_ififo.c). Ajoutez une cible `test` qui compile si besoin ce programme (via une dépendance), l'exécute, et compare sa sortie au fichier attendu ([sortie.txt](sortie.txt)).

2. Codez les différentes fonctions sur les files.

3. Assurez vous du bon fonctionnement de votre code via `make test`, et vérifiez la bonne gestion de la mémoire de votre code via `valgrind`.

> NB: nous réutiliserons potentiellement ce module de file d'entiers dans un prochain TP.
