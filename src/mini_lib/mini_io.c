/* TP 1 - mini_io.c : fin du programme et fichiers (exercice 12, puis partie 3 du sujet, exercices 23 a 32).
   SQUELETTE : les fonctions existent pour que tout compile, mais elles ne font encore rien
   (sauf mini_write_all, qui vous est donnee). */
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <unistd.h>
#include "mini_lib.h"

/* Exercice 23 : declarez ici la variable globale  myfile_list  (le debut de la liste des fichiers ouverts). */

/* FOURNIE : ecrit les n octets qui commencent a l'adresse buf sur le descripteur fd.
   write() a le droit d'ecrire moins que ce qu'on lui demande : on le rappelle jusqu'a ce que tout soit ecrit.
   Retourne 0 si tout a ete ecrit, -1 en cas d'erreur (la cause est dans errno). */
int mini_write_all(int fd, const void *buf, size_t n)
{
	const unsigned char *p = buf;     /* la zone a ecrire, vue comme une suite d'octets */
	size_t fait = 0;                  /* nombre d'octets deja ecrits */

	while (fait < n) {
		ssize_t r = write(fd, p + fait, n - fait);
		if (r == -1) {
			if (errno == EINTR)       /* ecriture interrompue par un signal : on recommence simplement */
				continue;
			return -1;
		}
		fait += (size_t)r;            /* r octets ont ete ecrits : il en reste n - fait */
	}
	return 0;
}

/* Exercice 12 (puis completee aux exercices 16 et 28). */
void mini_exit(int code)
{
	(void)code;   /* a supprimer quand vous ecrivez le vrai code */
}

/* Exercice 24. */
MYFILE *mini_fopen(const char *file, char mode)
{
	(void)file; (void)mode;
	errno = ENOSYS;                   /* ENOSYS : "fonction pas encore ecrite" */
	return NULL;
}

/* Exercice 25. */
ssize_t mini_fread(void *buffer, size_t size_element, size_t number_element, MYFILE *file)
{
	(void)buffer; (void)size_element; (void)number_element; (void)file;
	return -1;
}

/* Exercice 26 (puis exercice 32). */
ssize_t mini_fwrite(const void *buffer, size_t size_element, size_t number_element, MYFILE *file)
{
	(void)buffer; (void)size_element; (void)number_element; (void)file;
	return -1;
}

/* Exercice 27. */
int mini_fflush(MYFILE *file)
{
	(void)file;
	return -1;
}

/* Exercice 29. */
int mini_fclose(MYFILE *file)
{
	(void)file;
	return -1;
}

/* Exercice 30. */
int mini_fgetc(MYFILE *file)
{
	(void)file;
	return -2;
}

int mini_fputc(MYFILE *file, char c)
{
	(void)file; (void)c;
	return -1;
}

/* Exercice 31. */
ssize_t mini_getline(MYFILE *file, char *buf, size_t size)
{
	(void)file; (void)buf; (void)size;
	return -1;
}
