/* mini_lib.h : la liste des fonctions de votre bibliotheque (TP 1). NE MODIFIEZ PAS CE FICHIER.
   Seuls des appels systeme sont utilises dans la bibliotheque. */
#ifndef MINI_LIB_H
#define MINI_LIB_H

#include <stddef.h>
#include <sys/types.h>

#define BUF_SIZE       1024     /* tampon de mini_printf */
#define IOBUFFER_SIZE  2048     /* tampons de lecture / ecriture de MYFILE */
#define MINI_EOF       (-1)

/* ------------------------------------------------------------------ memoire */
void *mini_calloc(size_t size_element, size_t number_element);   /* NULL si echec (errno = ENOMEM) ; zone remplie de 0 */
void  mini_free(void *ptr);
void  mini_exit(int code);                                        /* vide tous les tampons puis _exit(code) */

/* ------------------------------------------------------------------ chaines */
void    mini_printf(const char *msg);                             /* sortie standard bufferisee */
int     mini_flush_stdout(void);                                  /* force l'affichage du tampon de mini_printf */
ssize_t mini_scanf(char *buffer, size_t size_buffer);             /* lit au plus size_buffer-1 octets, termine par '\0' */
size_t  mini_strlen(const char *s);
size_t  mini_strlcpy(char *dst, const char *src, size_t size);    /* copie bornee ; retourne strlen(src) : >= size <=> troncature */
int     mini_strcmp(const char *s1, const char *s2);
int     mini_strncmp(const char *s1, const char *s2, size_t n);
const char *mini_strstr(const char *meule, const char *aiguille);
void   *mini_memcpy(void *dst, const void *src, size_t n);
void   *mini_memset(void *dst, int c, size_t n);
void    mini_perror(const char *message);                         /* "message: erreur N" sur la sortie d'erreur */
size_t  mini_itoa(long valeur, char *buf, size_t taille);         /* nombre de caracteres ecrits (0 si buf trop petit) */
int     mini_atoi(const char *s, long *resultat);                 /* 0 si ok, -1 si ce n'est pas un nombre valide */

/* ------------------------------------------------------------------ entrees / sorties bufferisees */
typedef struct MYFILE {
	int fd;
	unsigned char *buffer_read;        /* alloue au premier mini_fread */
	unsigned char *buffer_write;       /* alloue au premier mini_fwrite */
	int ind_read;                      /* prochain octet a donner ; -1 : tampon non alloue */
	int lus;                           /* octets VALIDES dans buffer_read (un read peut en rendre moins que IOBUFFER_SIZE) */
	int ind_write;                     /* octets en attente dans buffer_write ; -1 : tampon non alloue */
	int mode;                          /* 'r', 'w', 'b', 'a' */
	struct MYFILE *next;               /* liste des fichiers ouverts (pour tout vider a la sortie) */
} MYFILE;

MYFILE *mini_fopen(const char *file, char mode);
ssize_t mini_fread(void *buffer, size_t size_element, size_t number_element, MYFILE *file);        /* octets lus, 0 en fin, -1 erreur */
ssize_t mini_fwrite(const void *buffer, size_t size_element, size_t number_element, MYFILE *file); /* octets ecrits ou -1 */
int     mini_fflush(MYFILE *file);                                /* 0 ou -1 */
int     mini_fclose(MYFILE *file);                                /* 0 ou -1 */
int     mini_fgetc(MYFILE *file);                                 /* octet (0..255), MINI_EOF en fin ou -2 en erreur */
int     mini_fputc(MYFILE *file, char c);                         /* 0 ou -1 */
ssize_t mini_getline(MYFILE *file, char *buf, size_t size);       /* ligne SANS '\n' ; longueur, ou -1 en fin de fichier / erreur */

/* ecriture complete (boucle sur les ecritures partielles) : utilitaire commun */
int mini_write_all(int fd, const void *buf, size_t n);

#endif
