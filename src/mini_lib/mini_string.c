/* TP 1 - mini_string.c : affichage et chaines de caracteres (partie 2 du sujet, exercices 13 a 22 ; mini_memset : exercice 4).
   SQUELETTE : les fonctions existent pour que tout compile, mais elles ne font encore rien. */
#include <errno.h>
#include <stddef.h>
#include <unistd.h>
#include "mini_lib.h"

/* Exercice 13 : declarez ici les deux variables globales du tampon d'affichage (buffer et ind). */
static char *buffer = NULL;
static size_t ind  = 0;
/* Exercice 14. */
void mini_printf(const char *msg)
{
	(void)msg;   /* a supprimer quand vous ecrivez le vrai code */
}

/* Exercice 14 (etape 2). */
int mini_flush_stdout(void)
{
	return -1;
}

/* Exercices 17 et 18. */
ssize_t mini_scanf(char *buffer, size_t size_buffer)
{
	(void)buffer; (void)size_buffer;
	return -1;
}

/* Exercice 4. */
void *mini_memset(void *dst, int c, size_t n)
{
	unsigned char *d = dst ;

	for(size_t i = 0; i < n ; i++)
	{
		d[i]  = (unsigned char)c;
	}

	return dst;
}

/* Exercice 20. */
size_t mini_strlen(const char *s)
{
	(void)s;
	return 0;
}

int mini_strcmp(const char *s1, const char *s2)
{
	(void)s1; (void)s2;
	return 0;
}

int mini_strncmp(const char *s1, const char *s2, size_t n)
{
	(void)s1; (void)s2; (void)n;
	return 0;
}

void *mini_memcpy(void *dst, const void *src, size_t n)
{
	(void)src; (void)n;
	return dst;
}

size_t mini_strlcpy(char *dst, const char *src, size_t size)
{
	(void)dst; (void)src; (void)size;
	return 0;
}

const char *mini_strstr(const char *meule, const char *aiguille)
{
	(void)meule; (void)aiguille;
	return NULL;
}

/* Exercice 21. */
size_t mini_itoa(long valeur, char *buf, size_t taille)
{
	(void)valeur; (void)buf; (void)taille;
	return 0;
}

int mini_atoi(const char *s, long *resultat)
{
	(void)s; (void)resultat;
	return -1;
}

/* Exercice 22. */
void mini_perror(const char *message)
{
	(void)message;
}
