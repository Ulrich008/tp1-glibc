/* tests/main.c : VOTRE programme d'essai. Lancez-le avec :  make essai
   Remplacez le contenu de main() au fur et a mesure des exercices.
   Ce programme a le droit d'utiliser printf (pas votre bibliotheque). */
#include <stdio.h>
#include "mini_lib.h"

int main(void)
{
	char nom[8];
	mini_printf("Votre nom ? \n");
	ssize_t n = mini_scanf(nom, sizeof nom);
	if (n < 0)
	mini_exit(1);
	mini_printf("Bonjour ");
	mini_printf(nom);
	mini_printf("\n");
	mini_exit(0);
}
