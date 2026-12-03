/* TP 1 - mini_io.c : fin du programme et fichiers (exercice 12, puis partie 3 du sujet, exercices 23 a 32).
   SQUELETTE : les fonctions existent pour que tout compile, mais elles ne font encore rien
   (sauf mini_write_all, qui vous est donnee). */
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/types.h>
#include "mini_lib.h"

/* Exercice 23 : declarez ici la variable globale  myfile_list  (le debut de la liste des fichiers ouverts). */
static MYFILE *myfile_list = NULL;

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
	mini_flush_stdout();
	MYFILE *f = myfile_list;
	while (f != NULL) {
		mini_fflush(f);
		f = f->next;
	}
	_exit(code);
}

/* Exercice 24. */
MYFILE *mini_fopen(const char *file, char mode)
{
	int options;
	switch (mode) {
		case 'r':
			options = O_RDONLY;
			break;
		case 'w':
			options = O_WRONLY | O_CREAT | O_TRUNC;
			break;
		case 'a':
			options = O_WRONLY | O_CREAT | O_APPEND;
			break;
		case 'b':
			options = O_RDWR;
			break;
		default:
			errno = EINVAL;
			return NULL;
	}

	int fd = open(file, options, 0644);
	if (fd == -1) {
		return NULL;
	}

	MYFILE *f = mini_calloc(1, sizeof(MYFILE));
	if (f == NULL) {
		close(fd);
		return NULL;
	}

	f->fd = fd;
	f->mode = mode;
	f->ind_read = -1;
	f->ind_write = -1;
	f->buffer_read = NULL;
	f->buffer_write = NULL;
	f->lus = 0;
	f->next = myfile_list;
	myfile_list = f;

	return f;
}

/* Exercice 25. */
ssize_t mini_fread(void *buffer, size_t size_element, size_t number_element, MYFILE *file)
{
	if (size_element == 0 || number_element == 0) {
		return 0;
	}
	if (number_element > SIZE_MAX / size_element) {
		return -1;
	}
	size_t demande = size_element * number_element;

	if (file->ind_read == -1) {
		file->buffer_read = mini_calloc(1, IOBUFFER_SIZE);
		if (file->buffer_read == NULL) {
			return -1;
		}
		file->ind_read = 0;
		file->lus = 0;
	}

	size_t fait = 0;
	while (fait < demande) {
		if (file->ind_read == file->lus) {
			ssize_t n = read(file->fd, file->buffer_read, IOBUFFER_SIZE);
			if (n == -1) {
				return -1;
			}
			if (n == 0) {
				break;
			}
			file->lus = (int)n;
			file->ind_read = 0;
		}

		size_t disponible = file->lus - file->ind_read;
		size_t reste = demande - fait;
		size_t a_copier = (disponible < reste) ? disponible : reste;

		mini_memcpy((unsigned char *)buffer + fait, file->buffer_read + file->ind_read, a_copier);
		file->ind_read += (int)a_copier;
		fait += a_copier;
	}

	return (ssize_t)fait;
}

/* Exercice 26 (puis exercice 32). */
ssize_t mini_fwrite(const void *buffer, size_t size_element, size_t number_element, MYFILE *file)
{
	if (size_element == 0 || number_element == 0) {
		return 0;
	}
	if (number_element > SIZE_MAX / size_element) {
		return -1;
	}
	size_t a_ecrire = size_element * number_element;

	/* Exercice 32 : mode 'b' - reculer si le tampon de lecture contient des octets non consommés */
	if (file->mode == 'b' && file->ind_read != -1 && file->ind_read < file->lus) {
		off_t offset = file->lus - file->ind_read;
		if (lseek(file->fd, -offset, SEEK_CUR) == (off_t)-1) {
			return -1;
		}
		file->ind_read = 0;
		file->lus = 0;
	}

	if (file->ind_write == -1) {
		file->buffer_write = mini_calloc(1, IOBUFFER_SIZE);
		if (file->buffer_write == NULL) {
			return -1;
		}
		file->ind_write = 0;
	}

	for (size_t i = 0; i < a_ecrire; i++) {
		file->buffer_write[file->ind_write] = ((unsigned char *)buffer)[i];
		file->ind_write++;
		if (file->ind_write == IOBUFFER_SIZE) {
			if (mini_fflush(file) == -1) {
				return -1;
			}
		}
	}

	return (ssize_t)a_ecrire;
}

/* Exercice 27. */
int mini_fflush(MYFILE *file)
{
	if (file->ind_write <= 0) {
		return 0;
	}
	if (mini_write_all(file->fd, file->buffer_write, file->ind_write) == -1) {
		return -1;
	}
	file->ind_write = 0;
	return 0;
}

/* Exercice 29. */
int mini_fclose(MYFILE *file)
{
	int flush_result = mini_fflush(file);

	if (myfile_list == file) {
		myfile_list = file->next;
	} else {
		MYFILE *prev = myfile_list;
		while (prev != NULL && prev->next != file) {
			prev = prev->next;
		}
		if (prev != NULL) {
			prev->next = file->next;
		}
	}

	int close_result = close(file->fd);

	if (file->buffer_read != NULL) {
		mini_free(file->buffer_read);
	}
	if (file->buffer_write != NULL) {
		mini_free(file->buffer_write);
	}
	mini_free(file);

	if (flush_result == -1 || close_result == -1) {
		return -1;
	}
	return 0;
}

/* Exercice 30. */
int mini_fgetc(MYFILE *file)
{
	unsigned char c;
	ssize_t n = mini_fread(&c, 1, 1, file);
	if (n == -1) {
		return -2;
	}
	if (n == 0) {
		return MINI_EOF;
	}
	return (int)c;
}

int mini_fputc(MYFILE *file, char c)
{
	ssize_t n = mini_fwrite(&c, 1, 1, file);
	if (n == -1) {
		return -1;
	}
	return 0;
}

/* Exercice 31. */
ssize_t mini_getline(MYFILE *file, char *buf, size_t size)
{
	if (size == 0) {
		return -1;
	}
	size_t len = 0;
	int c;

	while ((c = mini_fgetc(file)) != MINI_EOF) {
		if (c == '\n') {
			break;
		}
		if (len < size - 1) {
			buf[len] = (char)c;
			len++;
		}
	}

	if (c == MINI_EOF && len == 0) {
		return -1;
	}

	buf[len] = '\0';
	return (ssize_t)len;
}
