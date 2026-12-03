# fichiers-programmation-systeme-tp1-tp1-f

Programmation système — TP 1 — Mini-GLIBC : une bibliothèque C minimale — Fichie


Exercice 2 – Découvrir les fichiers fournis


**a) Comparaison des adresses**
L'adresse « zone obtenue » est égale à l'adresse « avant ».
l'augmentation.

**b) Vérification de la différence entre les adresses**

Avant : `0x618a3af41000`

Après : `0x618a3af41064`

La différence est :

`0x618a3af41064 - 0x618a3af41000 = 0x64`

Or, `0x64` en hexadécimal correspond à `100` en décimal.

Le tas a donc bien grandi de 100 octets.

**c) Affichage de la valeur retournée en cas d'échec**

Lorsqu'un appel à `sbrk` échoue, il retourne `(void *)-1`, qui correspond à la valeur `-1` interprétée comme une adresse.

Lors de son affichage avec le format `%p`, cette valeur apparaît sous la forme `0xffffffffffffffff` sur une architecture 64 bits, ce qui correspond à la représentation hexadécimale de la valeur `-1` sur 64 bits (tous les bits sont à 1).

Exercice 3 – Une première version de mini_calloc


Exercice 4 – Remplir la zone de zéros
Il est utile de remplir la zone mémoire avec des zéros avant de la donner, car cela permet de garantir que la mémoire allouée est initialisée et ne contient pas de données résiduelles.

Exercice 5 – Que fait vraiment free ?
a) Après free(p), la mémoire n'est généralement pas rendue immédiatement au noyau. Elle est marquée comme libre par le gestionnaire de mémoire du programme, afin de pouvoir être réutilisée lors d'une prochaine allocation. Le tas ne rétrécit donc pas nécessairement.

b) Si les zones A, B et C ont été allouées dans cet ordre et que B est libérée alors que C se trouve toujours après B, on ne peut pas simplement rendre B au noyau en reculant la limite du tas avec sbrk(). En effet, sbrk() permet de déplacer la fin du tas et, en reculant cette limite au niveau de B, on risquerait également de supprimer la zone C, qui est encore utilisée.

Exercice 8

Lors du premier appel :
- la zone est effacée ;
- son statut passe à 0.
Lors du deuxième appel :
- la fiche est toujours présente dans la liste ;
- l'adresse correspond toujours ;
- la zone est de nouveau remplie de zéros ;
- son statut reste à 0.

Est-ce grave ?
Ma  fonction tolère ce deuxième appel, mais cela ne signifie pas que la double libération est sans danger en général. Dans la vraie bibliothèque C, appeler free deux fois sur la même adresse constitue un comportement indéfini. Cela peut provoquer des corruptions mémoire ou être exploité par un attaquant.

b)
ne zone mémoire peut contenir des informations sensibles, par exemple :
- un mot de passe ;
- une clé cryptographique ;
- un jeton d'authentification.
Si on marque simplement cette zone comme libre sans effacer son contenu, les anciennes données peuvent rester en mémoire et être accessibles lors d'une réutilisation incorrecte de cette zone.

Voici l'instruction  qui permet de le faire 

mini_memset(current->zone, 0, current->size);


Exercice 9:

4) Lorsqu'une zone est libérée, son contenu peut rester en mémoire.


Exercice 12

La fonction _exit est l'appel système (section 2 du manuel), tandis que exit est une fonction de la bibliothèque standard C (section 3) qui effectue plusieurs opérations de nettoyage avant d'appeler finalement _exit.

Exercice 15 :

a) Le texte « fin sans retour » se trouve dans le tampon (buffer) au moment où le programme se termine. Il n'a pas été écrit car il n'y a pas de '\n' pour déclencher le flush automatique, et le programme s'est terminé avant que le tampon ne soit plein.

b) Le texte « sans retour a la ligne, » s'affiche quand même parce qu'il est suivi de « suite de la ligne » puis de '\n'. Le '\n' final déclenche le flush du tampon, donc tout ce qui précède (y compris « sans retour a la ligne, ») est écrit.

Exercice 16 :
Les quatre write correspondent ainsi aux appels à mini_printf :
- 1er write : dû à mini_printf("ligne 1\n") - le '\n' déclenche le flush
- 2ème write : dû à mini_printf("ligne 2\n") - le '\n' déclenche le flush
- 3ème write : dû à mini_printf("\n") après "suite de la ligne" - le '\n' déclenche le flush du tampon qui contenait "sans retour a la ligne, suite de la ligne"
- 4ème write : dû à mini_exit - il vide le tampon qui contenait "fin sans retour"

Sans tampon, il y aurait eu six write (un pour chaque appel à mini_printf). Le tampon permet de regrouper plusieurs écritures en un seul appel système .


Exercice 18

1. Quand on tape "Maximilien" (8 lettres ou plus), le programme affiche après « Bonjour » des caractères aléatoires ou des parties de la mémoire qui ne devraient pas être là. En relançant plusieurs fois, le résultat change car le contenu de la mémoire après le tableau varie.

2. Ce qu'on voit s'explique ainsi : mini_printf sait où s'arrêter dans une chaîne en cherchant le caractère '\0' (terminateur nul). Après un read de 8 caractères sans correction, le tableau nom contient exactement ces 8 octets lus, mais PAS de '\0' à la fin. Quand mini_printf essaie d'afficher nom, elle avance jusqu'à trouver un '\0' par hasard dans la mémoire qui suit le tableau, ce qui provoque l'affichage de caractères aléatoires. Après la correction (ajout du '\0' par mini_scanf), le programme ne déborde plus car la chaîne est correctement terminée.

3. Avec Bob, une ligne vide apparaît après « Bonjour Bob » parce que read inclut le caractère '\n' (retour à la ligne) dans ce qu'il lit. Quand l'utilisateur tape "Bob" puis Entrée, read lit "Bob\n". Notre mini_scanf ajoute le '\0' à la fin, donc le tableau contient "Bob\n\0". Quand mini_printf affiche cette chaîne, elle affiche "Bob" puis le '\n' provoque un passage à la ligne, ce qui crée la ligne vide apparente.
