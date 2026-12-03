/* TP 1 - mini_memory.c : la memoire (partie 1 du sujet, exercices 3 a 11).
   SQUELETTE : les fonctions existent pour que tout compile, mais elles ne font encore rien.
   Suivez le sujet, un exercice a la fois, et relancez "make essai" ou "make test-lib" apres chacun. */
#include <errno.h>
#include <stddef.h>
#include <unistd.h>
#include <stdint.h>
#include "mini_lib.h"

/* Exercice 6 : definissez ici la structure  struct malloc_element  (la "fiche" d'une zone). */

struct malloc_element {
	void *zone ;
	size_t size;
	int status ;
	struct malloc_element *next_malloc;
};
/* Exercice 7 : declarez ici la variable globale  malloc_list  (le debut de la liste des fiches). */
 static struct malloc_element *malloc_list = NULL;

/* Exercices 3, 4, 7, 9 et 11. */
/* Exercice 11 (facultatif): fonction*/
static size_t arrondi(size_t n) {
    size_t reste = n % 16;
    if (reste == 0) {
        return n;
    }
    if (n > SIZE_MAX - 16) {
        return n;
    }
    return n + (16 - reste);
}


void *mini_calloc(size_t size_element, size_t number_element)

{
	/* Les deux lignes suivantes evitent un avertissement tant que les parametres ne servent pas :
	   supprimez-les quand vous ecrivez le vrai code. */
	// (void)size_element;
	// (void)number_element;

	/* Exercice 11:Dépassement contre la multiplication*/
	if(size_element == 0 || number_element == 0)
	{
		return NULL;
	}
	if(number_element > SIZE_MAX / size_element)
	{
		errno = ENOMEM;
		return NULL;
	}
	size_t taille = size_element * number_element;
/* Exercices 3*/
	struct malloc_element *current = malloc_list;

	while(current != NULL)
	{
		if(current->status == 0 && current->size >= taille)
		{
			current->status = 1;
			mini_memset(current->zone, 0 , current->size);
			return current->zone;
		}
		
		current = current->next_malloc;
	}

	size_t struct_size = arrondi(sizeof(struct malloc_element));
	if (taille > SIZE_MAX - struct_size) {
		errno = ENOMEM;
		return NULL;
	}


	void *p = sbrk((intptr_t)(sizeof(struct malloc_element)+taille));

	if(p == (void *)-1)
	{
		errno = ENOMEM;
		return NULL ;
	}

	struct malloc_element *e = p;

	e->zone = (char *)p + sizeof(struct malloc_element);
	e->size = taille;
	e->status = 1;
	e->next_malloc = NULL;


	mini_memset(e->zone, 0, taille);

	if(malloc_list == NULL)
	{
		malloc_list = e;
	}
	else
	{
		struct malloc_element  *current = malloc_list;

		while(current->next_malloc  != NULL)
		{
			current = current->next_malloc;
		}

		 current->next_malloc = e;
	}
	return e->zone;
}

/* Exercice 8. */
void mini_free(void *ptr)
{
	if(ptr == NULL)
	{
	  return ;
	} 

	struct malloc_element *current = malloc_list;
	
	while(current != NULL)
	{
		if(current->zone == ptr)
		{
			mini_memset(current->zone, 0, current->size);
			current->status  = 0 ;
			return;
		}
		
		current = current->next_malloc;

	}
	
}
