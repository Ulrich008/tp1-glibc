/* tests/main.c : VOTRE programme d'essai. Lancez-le avec :  make essai
   Remplacez le contenu de main() au fur et a mesure des exercices.
   Ce programme a le droit d'utiliser printf (pas votre bibliotheque). */
#include <stdio.h>
#include "mini_lib.h"

int main(void)
{
	int *t = mini_calloc(sizeof(int), 5);        /* un tableau de 5 entiers */
	if (t == NULL) {
		printf("mini_calloc a echoue\n");
		return 1;
	}
	printf("adresse du tableau : %p\n", (void *)t);
	for (int i = 0; i < 5; i++)
		t[i] = i * 10;
	for (int i = 0; i < 5; i++)
		printf("t[%d] = %d\n", i, t[i]);
	mini_exit(0);
}
