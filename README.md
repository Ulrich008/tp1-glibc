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

Pourquoi faut-il absolument remettre la zone à zéro quand on la réutilise ?
Si on ne remet pas la zone à zéro, le nouveau propriétaire de la zone pourrait voir les données que l'ancien propriétaire y avait stockées. Cela pourrait être :
- des données sensibles (mots de passe, clés cryptographiques)
- des données confidentielles
- des données partiellement corrompues qui pourraient causer des bugs
Remettre à zéro garantit que chaque allocation fournit une mémoire propre et initialisée.

Exercice 10 :

4) Calcul de la différence entre les adresses b et a :
Si b = 0x5593ed7710b0 et a = 0x5593ed771020, alors b - a = 0x90 en hexadécimal, soit 144 en décimal.

D'où viennent les octets en plus ?
La différence de 44 octets (144 - 100 = 44) correspond à la taille de la structure malloc_element qui est stockée devant chaque zone allouée. Cette structure contient les métadonnées de la zone (adresse, taille, statut, pointeur vers la fiche suivante). Lorsqu'on demande 100 octets, mini_calloc réserve en réalité sizeof(struct malloc_element) + 100 octets, et retourne l'adresse qui commence juste après la structure.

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

Sans tampon, il y aurait eu six write (un pour chaque appel à mini_printf). Le tampon permet de regrouper plusieurs écritures en un seul appel système.

Exercice 18 :

Qu'observe-t-on avec un nom de 8 lettres ou plus ?
Le programme affiche des caractères aléatoires après « Bonjour » car le tableau nom ne contient pas de '\0' pour terminer la chaîne. La fonction mini_printf continue à lire au-delà du tableau jusqu'à trouver un '\0' dans la mémoire alentour.

Explication : read ne connaît pas la convention des chaînes C terminées par '\0'. Il range simplement les octets lus. Sans l'ajout du '\0', les fonctions de chaînes continuent à lire après la fin du tableau.

Après correction, avec Bob, une ligne vide apparaît car read inclut le '\n' de la touche Entrée dans la chaîne lue. Quand mini_printf affiche cette chaîne, le '\n' provoque un retour à la ligne.

Exercice 20 :

Défauts des fonctions non sûres :
a) Copier "bonjour tout le monde" dans un tableau de 8 caractères : essai_strcpy écrit au-delà du tableau, provoquant un débordement de tampon (buffer overflow). C'est une faille de sécurité grave.
b) Appeler essai_strlen sur un tableau sans '\0' : la fonction continue à lire indéfiniment jusqu'à trouver un '\0', provoquant potentiellement une erreur de segmentation.
c) Chaîne de plus de 2 milliards de caractères : le type int du compteur ne suffit pas, il déborderait et donnerait un résultat incorrect. C'est pourquoi mini_strlen utilise size_t.

Exercice 21 :

Pourquoi atoi("4x") retourne 4 et atoi("bonjour") retourne 0 sans signaler d'erreur est dangereux ?
C'est dangereux car le programme ne peut pas distinguer une entrée valide d'une entrée invalide. Si l'utilisateur tape "4x" au lieu de "42", le programme pensera avoir reçu 4 et continuera avec une valeur incorrecte, ce qui peut provoquer des comportements imprévisibles ou des bugs. Une fonction qui signale l'erreur permet au programme de demander à l'utilisateur de corriger sa saisie.

Exercice 28 :

Pourquoi faut-il terminer les programmes par mini_exit et non par _exit ?
mini_exit vide tous les tampons (affichage et fichiers) avant de terminer, garantissant que toutes les données sont bien écrites. _exit termine immédiatement sans nettoyer, ce qui peut entraîner la perte de données restant dans les tampons.

Que se passe-t-il si un programme plante (erreur de segmentation) alors que des données attendent dans un tampon ?
Les données sont perdues car le programme se termine brutalement sans appeler mini_exit pour vider les tampons. C'est pourquoi il est important de sauvegarder régulièrement les données critiques.

Exercice 29 :

Pourquoi faut-il vider le tampon avant de fermer le descripteur ?
Si on ferme le descripteur sans vider le tampon, les données qui y attendent ne seront jamais écrites dans le fichier. Elles seront perdues.

Pourquoi retirer la fiche de la liste avant de la libérer ?
Si on ne retire pas la fiche de la liste, mini_exit essaiera de vider le tampon d'un fichier déjà fermé, ce qui provoquerait une erreur. En retirant la fiche avant de la libérer, on s'assure que mini_exit ne trouvera plus ce fichier dans la liste.

Exercice 30 :

Pourquoi mini_fgetc retourne un int et non un char ?
mini_fgetc doit pouvoir retourner trois valeurs différentes :
- un octet lu (0 à 255)
- MINI_EOF (-1) pour indiquer la fin du fichier
- -2 pour indiquer une erreur

Un char (8 bits) ne peut représenter que 256 valeurs différentes (0 à 255 ou -128 à 127), ce qui ne suffit pas pour distinguer ces trois cas. Un int (32 bits) peut représenter beaucoup plus de valeurs, permettant de distinguer clairement les cas normaux des cas d'erreur.
