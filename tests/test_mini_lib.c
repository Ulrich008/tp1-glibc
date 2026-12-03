/* Tests de la bibliotheque mini_lib (TP 1).
   Lancer :  make test-lib
   Chaque ligne dit en francais ce qui est verifie :
       [ OK  ]  la verification passe
       [ECHEC]  la verification echoue : c'est la que vous devez travailler
   Les tests sont dans l'ordre du sujet. Quand une partie n'est pas encore ecrite, le test s'arrete
   a cette partie ("ARRET") : inutile de regarder plus loin tant qu'elle ne marche pas.
   Ce fichier de test a le droit d'utiliser printf et strcmp : votre bibliotheque, elle, n'y a pas droit. */
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include "mini_lib.h"

static int echecs = 0;

static void partie(const char *nom)
{
	printf("\n== %s ==\n", nom);
}

/* verification ordinaire : on continue meme si elle echoue */
static void verifie(int condition, const char *quoi)
{
	printf("  [%s] %s\n", condition ? " OK  " : "ECHEC", quoi);
	if (!condition) echecs++;
}

/* verification indispensable : si elle echoue, la suite du test n'a pas de sens */
static void indispensable(int condition, const char *quoi)
{
	verifie(condition, quoi);
	if (!condition) {
		printf("\nARRET : corrigez d'abord le point ci-dessus (le reste du test en depend).\n");
		fflush(stdout);
		_exit(1);
	}
}

int main(void)
{
	/* ------------------------------------------------------------ exercices 3 a 11 */
	partie("Memoire (exercices 3 a 11)");
	char *a = mini_calloc(1, 100);
	indispensable(a != NULL, "mini_calloc(1, 100) retourne une adresse (pas NULL)");
	int zeros = 1;
	for (int i = 0; i < 100; i++) if (a[i] != 0) zeros = 0;
	verifie(zeros, "les 100 octets de la zone valent 0");
	strcpy(a, "secret");
	mini_free(a);
	char *b = mini_calloc(1, 50);
	indispensable(b != NULL, "apres mini_free, mini_calloc(1, 50) retourne une adresse");
	verifie(b == a, "la zone liberee est reutilisee (meme adresse que la premiere)");
	zeros = 1;
	for (int i = 0; i < 50; i++) if (b[i] != 0) zeros = 0;
	verifie(zeros, "la zone reutilisee est remise a 0 (on n'y retrouve pas \"secret\")");
	verifie(mini_calloc((size_t)-1, 2) == NULL, "une demande impossible (taille enorme x 2) est refusee : NULL");
	mini_free(b);
	mini_free(b);
	mini_free((void *)0x1234);
	verifie(1, "liberer deux fois, ou liberer une adresse inconnue, ne fait pas planter le programme");

	/* ------------------------------------------------------------ exercice 20 */
	partie("Chaines (exercice 20)");
	verifie(mini_strlen("abc") == 3, "mini_strlen(\"abc\") vaut 3");
	char d[4];
	verifie(mini_strlcpy(d, "abcdef", sizeof d) == 6, "mini_strlcpy retourne la longueur de la source (6)");
	verifie(strcmp(d, "abc") == 0, "mini_strlcpy dans un tableau de 4 : copie \"abc\" et termine par '\\0'");
	verifie(mini_strcmp("x", "x") == 0, "mini_strcmp de deux chaines identiques vaut 0");
	verifie(mini_strcmp("a", "b") < 0 && mini_strcmp("b", "a") > 0, "mini_strcmp(\"a\",\"b\") est negatif, mini_strcmp(\"b\",\"a\") positif");
	verifie(mini_strcmp("a\xe9", "a") > 0, "mini_strcmp compare des unsigned char (caractere accentue)");
	verifie(mini_strncmp("abcd", "abxx", 2) == 0 && mini_strncmp("abcd", "abxx", 3) != 0, "mini_strncmp ne compare que les n premiers caracteres");
	verifie(mini_strstr("bonjour le monde", "le") != NULL && mini_strstr("abc", "d") == NULL, "mini_strstr trouve \"le\" dans \"bonjour le monde\", pas \"d\" dans \"abc\"");

	/* ------------------------------------------------------------ exercice 21 */
	partie("Nombres (exercice 21)");
	char nb[24];
	verifie(mini_itoa(-12345, nb, sizeof nb) == 6 && strcmp(nb, "-12345") == 0, "mini_itoa(-12345) ecrit \"-12345\" (6 caracteres)");
	verifie(mini_itoa(0, nb, sizeof nb) == 1 && strcmp(nb, "0") == 0, "mini_itoa(0) ecrit \"0\"");
	verifie(mini_itoa(123456, nb, 4) == 0, "mini_itoa retourne 0 si le tableau est trop petit");
	long v = 0;
	verifie(mini_atoi("42", &v) == 0 && v == 42, "mini_atoi(\"42\") donne 42");
	verifie(mini_atoi("-7", &v) == 0 && v == -7, "mini_atoi(\"-7\") donne -7");
	verifie(mini_atoi("4x", &v) == -1, "mini_atoi(\"4x\") est refuse (caractere en trop)");
	verifie(mini_atoi("", &v) == -1, "mini_atoi(\"\") est refuse (chaine vide)");
	verifie(mini_atoi("99999999999999999999", &v) == -1, "mini_atoi refuse un nombre trop grand pour un long");

	/* ------------------------------------------------------------ exercices 24 a 32 */
	partie("Fichiers : ecriture (exercices 24, 26 a 30)");
	MYFILE *f = mini_fopen("mini_t.tmp", 'w');
	indispensable(f != NULL, "mini_fopen(\"mini_t.tmp\", 'w') ouvre le fichier");
	int ok = 1;
	for (int i = 0; i < 5000; i++) if (mini_fputc(f, (char)('a' + i % 26)) != 0) ok = 0;
	verifie(ok, "5000 appels a mini_fputc reussissent");
	verifie(mini_fwrite("\nfin\n", 1, 5, f) == 5, "mini_fwrite de 5 octets retourne 5");
	verifie(mini_fclose(f) == 0, "mini_fclose retourne 0");

	partie("Fichiers : lecture (exercices 25, 30 et 31)");
	f = mini_fopen("mini_t.tmp", 'r');
	indispensable(f != NULL, "mini_fopen(\"mini_t.tmp\", 'r') ouvre le fichier");
	char buf[6000];
	ssize_t n = mini_fread(buf, 1, sizeof buf, f);
	verifie(n == 5005, "mini_fread relit les 5005 octets ecrits (le fichier a bien ete ecrit en entier)");
	ok = (n == 5005);
	for (int i = 0; ok && i < 5000; i++) if (buf[i] != (char)('a' + i % 26)) ok = 0;
	verifie(ok, "le contenu relu est celui qui a ete ecrit");
	verifie(mini_fread(buf, 1, 10, f) == 0, "en fin de fichier, mini_fread retourne 0");
	mini_fclose(f);
	f = mini_fopen("mini_t.tmp", 'r');
	indispensable(f != NULL, "le fichier se rouvre");
	char l[100];
	ssize_t ln = mini_getline(f, l, sizeof l);
	verifie(ln == 99, "mini_getline : une ligne trop longue est coupee a 99 caracteres");
	ln = mini_getline(f, l, sizeof l);
	verifie(ln == 3 && strcmp(l, "fin") == 0, "mini_getline : la ligne suivante est \"fin\" (sans le retour a la ligne)");
	verifie(mini_getline(f, l, sizeof l) == -1, "mini_getline retourne -1 en fin de fichier");
	mini_fclose(f);

	partie("Fichiers : modes 'a' et 'b' (exercices 24 et 32)");
	f = mini_fopen("mini_t.tmp", 'a');
	indispensable(f != NULL, "mini_fopen en mode 'a' (ajout) ouvre le fichier");
	mini_fwrite("x", 1, 1, f);
	mini_fclose(f);
	f = mini_fopen("mini_t.tmp", 'b');
	indispensable(f != NULL, "mini_fopen en mode 'b' (lecture et ecriture) ouvre le fichier");
	verifie(mini_fread(buf, 1, 4, f) == 4, "mode 'b' : lecture de 4 octets");
	mini_fwrite("ZZ", 1, 2, f);
	mini_fclose(f);
	f = mini_fopen("mini_t.tmp", 'r');
	indispensable(f != NULL, "le fichier se rouvre");
	mini_fread(buf, 1, 10, f);
	verifie(memcmp(buf, "abcdZZghij", 10) == 0, "mode 'b' : ecrire apres avoir lu 4 octets remplace les octets 5 et 6");
	mini_fclose(f);
	verifie(mini_fopen("/nexiste/pas", 'r') == NULL, "ouvrir un fichier qui n'existe pas retourne NULL");
	verifie(mini_fopen("/tmp/x", 'z') == NULL, "un mode inconnu ('z') est refuse : NULL");

	/* ------------------------------------------------------------ exercices 14 a 16 */
	partie("Affichage (exercices 14 a 16) : les deux lignes suivantes doivent apparaitre");
	fflush(stdout);
	mini_printf("  affichage par mini_printf, avec retour a la ligne\n");
	mini_printf("  affichage par mini_printf, sans retour a la ligne : visible seulement si mini_exit vide le tampon");
	{
		char bilan[24];
		mini_itoa(echecs, bilan, sizeof bilan);
		mini_printf("\n\nBilan : ");
		mini_printf(bilan);
		mini_printf(" echec(s)\n");
	}
	mini_exit(echecs ? 1 : 0);
	return 1;   /* jamais atteint si mini_exit est ecrite : sinon le programme rend 1 */
}
