/* TP 1 - mini_string.c : affichage et chaines de caracteres (partie 2 du sujet, exercices 13 a 22 ; mini_memset : exercice 4).
   SQUELETTE : les fonctions existent pour que tout compile, mais elles ne font encore rien. */
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <unistd.h>
#include "mini_lib.h"

/* Exercice 13 : declarez ici les deux variables globales du tampon d'affichage (buffer et ind). */
static char *buffer = NULL;
static size_t ind  = 0;
/* Exercice 14. */
void mini_printf(const char *msg)
{
	if(buffer  == NULL )
	{
		buffer = mini_calloc(1,BUF_SIZE);
		if(buffer == NULL)
		{
			return;
		}
	}
	size_t i = 0;
	while(msg[i] != 0)
	{
		buffer[ind] = msg[i];
		ind++;
		if(ind == BUF_SIZE || msg[i] =='\n')
		{
			mini_flush_stdout();
		}
		i++;
	}
}

/* Exercice 14 (etape 2). */
int mini_flush_stdout(void)
{
	if(buffer == NULL || ind == 0)
	{
		return 0;
	}
	if(mini_write_all(STDOUT_FILENO,buffer,ind) == -1)
	{
		return -1;
	}
	ind  = 0;
	return 0;
}

/* Exercices 17 et 18. */
ssize_t mini_scanf(char *buffer, size_t size_buffer)
{
	if (size_buffer == 0) {
		return -1;
	}
	ssize_t n = read(STDIN_FILENO, buffer, size_buffer - 1);
	if (n == -1) {
		return -1;
	}
	buffer[n] = '\0';
	return n;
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

/* Exercice 19 : brouillons */
int essai_strlen(char *s)
{
	int len = 0;
	while (s[len] != '\0') {
		len++;
	}
	return len;
}

int essai_strcpy(char *s, char *d)
{
	int i = 0;
	while (s[i] != '\0') {
		d[i] = s[i];
		i++;
	}
	d[i] = '\0';
	return i;
}

int essai_strcmp(char *s1, char *s2)
{
	int i = 0;
	while (s1[i] != '\0' && s2[i] != '\0') {
		if (s1[i] != s2[i]) {
			return s1[i] - s2[i];
		}
		i++;
	}
	return s1[i] - s2[i];
}


/* Exercice 20. */
size_t mini_strlen(const char *s)
{
	size_t len = 0;
	while (s[len] != '\0') {
		len++;
	}
	return len;
}

int mini_strcmp(const char *s1, const char *s2)
{
	size_t i  = 0;
	while(s1[i] != '\0' && s2 [i] != '\0'){
		if(s1[i] != s2[i])
		{
			return (int)(unsigned char)s1[i] - (int)(unsigned char)s2[i];
		}
		i++;
	}
	return (int)(unsigned char)s1[i] - (int)(unsigned char)s2[i];
}

int mini_strncmp(const char *s1, const char *s2, size_t n)
{
	for (size_t i = 0; i < n; i++) {
		if (s1[i] == '\0' && s2[i] == '\0') {
			return 0;
		}
		if (s1[i] != s2[i]) {
			return (int)(unsigned char)s1[i] - (int)(unsigned char)s2[i];
		}
	}
	return 0;
}

void *mini_memcpy(void *dst, const void *src, size_t n)
{
	unsigned char *d = dst;
	const unsigned char *s = src;
	for (size_t i = 0; i < n; i++) {
		d[i] = s[i];
	}
	return dst;
}

size_t mini_strlcpy(char *dst, const char *src, size_t size)
{
	size_t n = mini_strlen(src);
	if (size == 0) {
		return n;
	}
	size_t to_copy = (n < size - 1) ? n : size - 1;
	mini_memcpy(dst, src, to_copy);
	dst[to_copy] = '\0';
	return n;
}

const char *mini_strstr(const char *meule, const char *aiguille)
{
	size_t len_aiguille = mini_strlen(aiguille);
	if (len_aiguille == 0) {
		return meule;
	}

	for (size_t i = 0; meule[i] != '\0'; i++) {
		size_t j = 0;
		while (aiguille[j] != '\0' && meule[i + j] == aiguille[j]) {
			j++;
		}
		if (aiguille[j] == '\0') {
			return &meule[i];
		}
	}
	return NULL;
}

/* Exercice 21. */
size_t mini_itoa(long valeur, char *buf, size_t taille)
{
	char temp[24];
	size_t i = 0;
	int negatif = 0;
	unsigned long abs_val;

	if (valeur < 0) {
		negatif = 1;
		abs_val = (unsigned long)(-valeur);
	} else {
		abs_val = (unsigned long)valeur;
	}

	do {
		temp[i++] = '0' + (abs_val % 10);
		abs_val /= 10;
	} while (abs_val > 0);

	if (negatif) {
		temp[i++] = '-';
	}

	if (i + 1 > taille) {
		return 0;
	}

	for (size_t j = 0; j < i; j++) {
		buf[j] = temp[i - 1 - j];
	}
	buf[i] = '\0';
	return i;
}

int mini_atoi(const char *s, long *resultat)
{
	if (s == NULL || s[0] == '\0') {
		return -1;
	}

	int negatif = 0;
	size_t i = 0;

	if (s[0] == '-') {
		negatif = 1;
		i = 1;
		if (s[1] == '\0') {
			return -1;
		}
	}

	long nombre = 0;
	while (s[i] != '\0') {
		if (s[i] < '0' || s[i] > '9') {
			return -1;
		}
		int chiffre = s[i] - '0';
		if (nombre > (LONG_MAX - chiffre) / 10) {
			return -1;
		}
		nombre = nombre * 10 + chiffre;
		i++;
	}

	if (negatif) {
		nombre = -nombre;
	}
	*resultat = nombre;
	return 0;
}

/* Exercice 22. */
void mini_perror(const char *message)
{
	int e = errno;
	char buf[24];
	size_t len = mini_itoa(e, buf, sizeof(buf));
	if (len == 0) {
		return;
	}
	mini_write_all(STDERR_FILENO, message, mini_strlen(message));
	mini_write_all(STDERR_FILENO, ": erreur ", 9);
	mini_write_all(STDERR_FILENO, buf, len);
	mini_write_all(STDERR_FILENO, "\n", 1);
}
